#pragma once

#include <glm.hpp>
#include <gtc/matrix_transform.hpp>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

class Node
{
public:
    Node() = default;
    virtual ~Node() = default;

    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;
    Node(Node&&) = delete;
    Node& operator=(Node&&) = delete;

    glm::vec3 position{ 0.f };
    glm::vec3 rotation{ 0.f };
    glm::vec3 scale{ 1.f };

    // Crea un nodo hijo y mantiene su propiedad dentro del grafo

    template<typename NodeType = Node, typename... Args>
    NodeType* add_child(Args&&... args)
    {
        static_assert(std::is_base_of_v<Node, NodeType>);

        auto child = std::make_unique<NodeType>(std::forward<Args>(args)...);
        NodeType* child_ptr = child.get();
        child_ptr->parent_ = this;
        children_.push_back(std::move(child));
        return child_ptr;
    }

    void clear_children()
    {
        children_.clear();
    }

    // Devuelve la transformacion local en el orden traslacion rotacion y escala

    glm::mat4 get_local_matrix() const
    {
        glm::mat4 matrix(1.f);
        matrix = glm::translate(matrix, position);
        matrix = glm::rotate(matrix, glm::radians(rotation.z), glm::vec3(0.f, 0.f, 1.f));
        matrix = glm::rotate(matrix, glm::radians(rotation.y), glm::vec3(0.f, 1.f, 0.f));
        matrix = glm::rotate(matrix, glm::radians(rotation.x), glm::vec3(1.f, 0.f, 0.f));
        matrix = glm::scale(matrix, scale);
        return matrix;
    }

    // Devuelve la transformacion global acumulando todos los nodos padre

    glm::mat4 get_uniform_matrix() const
    {
        const glm::mat4 local_matrix = get_local_matrix();
        return parent_ ? parent_->get_uniform_matrix() * local_matrix : local_matrix;
    }

    glm::vec3 get_world_position() const
    {
        return glm::vec3(get_uniform_matrix()[3]);
    }

    const Node* get_parent() const
    {
        return parent_;
    }

    const std::vector<std::unique_ptr<Node>>& get_children() const
    {
        return children_;
    }

private:
    Node* parent_ = nullptr;
    std::vector<std::unique_ptr<Node>> children_;
};
