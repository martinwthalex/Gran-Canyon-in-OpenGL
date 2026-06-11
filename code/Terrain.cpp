#include "Terrain.hpp"
#include "opengl-recipes.hpp"

#include <glm.hpp>
#include <utility>
#include <algorithm>
#include <cmath>

Terrain::~Terrain()
{
    clear_gpu();
}

Terrain::Terrain(Terrain&& other) noexcept
{
    vao_ = std::exchange(other.vao_, 0);
    vbo_ = std::exchange(other.vbo_, 0);
    ebo_ = std::exchange(other.ebo_, 0);
    index_count_ = std::exchange(other.index_count_, 0);
    heights_ = std::move(other.heights_);
    grid_w_ = std::exchange(other.grid_w_, 0);
    grid_h_ = std::exchange(other.grid_h_, 0);
    world_size_x_ = std::exchange(other.world_size_x_, 0.f);
    world_size_z_ = std::exchange(other.world_size_z_, 0.f);
}

Terrain& Terrain::operator=(Terrain&& other) noexcept
{
    if (this != &other)
    {
        clear_gpu();
        vao_ = std::exchange(other.vao_, 0);
        vbo_ = std::exchange(other.vbo_, 0);
        ebo_ = std::exchange(other.ebo_, 0);
        index_count_ = std::exchange(other.index_count_, 0);
        heights_ = std::move(other.heights_);
        grid_w_ = std::exchange(other.grid_w_, 0);
        grid_h_ = std::exchange(other.grid_h_, 0);
        world_size_x_ = std::exchange(other.world_size_x_, 0.f);
        world_size_z_ = std::exchange(other.world_size_z_, 0.f);
    }
    return *this;
}

void Terrain::clear_gpu()
{
    if (ebo_) glDeleteBuffers(1, &ebo_);
    if (vbo_) glDeleteBuffers(1, &vbo_);
    if (vao_) glDeleteVertexArrays(1, &vao_);
    ebo_ = vbo_ = vao_ = 0;
    index_count_ = 0;
    heights_.clear();
    grid_w_ = 0;
    grid_h_ = 0;
    world_size_x_ = 0.f;
    world_size_z_ = 0.f;
}

static float sample_height_clamped(const uint8_t* pixels, int img_w, int img_h, int x, int y)
{
    x = glm::clamp(x, 0, img_w - 1);
    y = glm::clamp(y, 0, img_h - 1);
    return pixels[y * img_w + x] / 255.0f;
}

void Terrain::compute_normals(std::vector<glm::vec3>& positions, const std::vector<unsigned>& indices,
    std::vector<glm::vec3>& normals)
{
    
    normals.assign(positions.size(), glm::vec3(0.f));

    for (size_t i = 0; i + 2 < indices.size(); i += 3)
    {
        unsigned i0 = indices[i + 0];
        unsigned i1 = indices[i + 1];
        unsigned i2 = indices[i + 2];

        const glm::vec3& p0 = positions[i0];
        const glm::vec3& p1 = positions[i1];
        const glm::vec3& p2 = positions[i2];

        glm::vec3 n = glm::normalize(glm::cross(p1 - p0, p2 - p0));
        normals[i0] += n;
        normals[i1] += n;
        normals[i2] += n;
    }

    for (auto& n : normals)
    {
        float len = glm::length(n);
        n = (len > 0.f) ? (n / len) : glm::vec3(0.f, 1.f, 0.f);
    }
}

bool Terrain::build_from_heightmap(
    const std::string& heightmap_path,
    unsigned grid_w, unsigned grid_h,
    float world_size_x, float world_size_z,
    float max_height
)
{
    clear_gpu();

    if (grid_w < 2 || grid_h < 2 || world_size_x <= 0.f || world_size_z <= 0.f)
        return false;

    // Cargamos imagen en escala de grises
    
    auto img = udit::load_image<uint8_t>(heightmap_path);
    if (!img)
        return false;

    const int img_w = (int)img->get_width();
    const int img_h = (int)img->get_height();
    const uint8_t* pixels = reinterpret_cast<const uint8_t*>(img->colors());

    // Generamos posiciones

    std::vector<glm::vec3> positions;
    positions.reserve((size_t)grid_w * (size_t)grid_h);
    heights_.reserve((size_t)grid_w * (size_t)grid_h);

    grid_w_ = grid_w;
    grid_h_ = grid_h;
    world_size_x_ = world_size_x;
    world_size_z_ = world_size_z;

    const float dx = world_size_x / float(grid_w - 1);
    const float dz = world_size_z / float(grid_h - 1);

    for (unsigned z = 0; z < grid_h; ++z)
    {
        for (unsigned x = 0; x < grid_w; ++x)
        {
            
            int px = int((float(x) / float(grid_w - 1)) * float(img_w - 1));
            int pz = int((float(z) / float(grid_h - 1)) * float(img_h - 1));

            float h01 = sample_height_clamped(pixels, img_w, img_h, px, pz);
            float y = h01 * max_height;
            heights_.push_back(y);

            float wx = -world_size_x * 0.5f + float(x) * dx;
            float wz = -world_size_z * 0.5f + float(z) * dz;

            positions.push_back(glm::vec3(wx, y, wz));

        }
    }

    // Genera dos triangulos por cada celda

    std::vector<unsigned> indices;
    indices.reserve((size_t)(grid_w - 1) * (size_t)(grid_h - 1) * 6);

    auto idx = [grid_w](unsigned x, unsigned z) { return z * grid_w + x; };

    for (unsigned z = 0; z < grid_h - 1; ++z)
    {
        for (unsigned x = 0; x < grid_w - 1; ++x)
        {
            unsigned i0 = idx(x, z);
            unsigned i1 = idx(x + 1, z);
            unsigned i2 = idx(x, z + 1);
            unsigned i3 = idx(x + 1, z + 1);

            // triangulo 1: i0, i2, i1
            indices.push_back(i0);
            indices.push_back(i2);
            indices.push_back(i1);

            // triangulo 2: i1, i2, i3
            indices.push_back(i1);
            indices.push_back(i2);
            indices.push_back(i3);
        }
    }

    // Normales

    std::vector<glm::vec3> normals;
    compute_normals(positions, indices, normals);

    struct Vtx { glm::vec3 p; glm::vec3 n; };
    std::vector<Vtx> vtx;
    vtx.reserve(positions.size());
    for (size_t i = 0; i < positions.size(); ++i)
        vtx.push_back({ positions[i], normals[i] });

    // Subir a GPU

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, vtx.size() * sizeof(Vtx), vtx.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned), indices.data(), GL_STATIC_DRAW);

    // aPos

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vtx), (void*)offsetof(Vtx, p));

    // aNormal

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vtx), (void*)offsetof(Vtx, n));

    glBindVertexArray(0);

    index_count_ = (GLsizei)indices.size();
    return true;
}

void Terrain::draw() const
{
    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, index_count_, GL_UNSIGNED_INT, (void*)0);
    glBindVertexArray(0);
}

float Terrain::get_height_at(float world_x, float world_z) const
{
    if (heights_.empty() || grid_w_ < 2 || grid_h_ < 2)
        return 0.f;

    const float grid_x = glm::clamp(
        world_x / world_size_x_ + 0.5f,
        0.f,
        1.f
    ) * float(grid_w_ - 1);

    const float grid_z = glm::clamp(
        world_z / world_size_z_ + 0.5f,
        0.f,
        1.f
    ) * float(grid_h_ - 1);

    const unsigned x0 = (unsigned)std::floor(grid_x);
    const unsigned z0 = (unsigned)std::floor(grid_z);
    const unsigned x1 = std::min(x0 + 1, grid_w_ - 1);
    const unsigned z1 = std::min(z0 + 1, grid_h_ - 1);
    const float tx = grid_x - float(x0);
    const float tz = grid_z - float(z0);

    const auto height = [this](unsigned x, unsigned z)
    {
        return heights_[size_t(z) * size_t(grid_w_) + size_t(x)];
    };

    const float top = glm::mix(height(x0, z0), height(x1, z0), tx);
    const float bottom = glm::mix(height(x0, z1), height(x1, z1), tx);
    return glm::mix(top, bottom, tz);
}
