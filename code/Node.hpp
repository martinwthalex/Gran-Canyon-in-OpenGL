/**
 * @file Node.hpp
 * @brief Declara el nodo base del grafo de escena
 */
#pragma once

#include <glm.hpp>
#include <gtc/matrix_inverse.hpp>
#include <gtc/matrix_transform.hpp>
#include <algorithm>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

/**
 * @brief Nodo transformable con jerarquia padre-hijo
 *
 * Cada nodo mantiene posicion, rotacion y escala locales. La matriz global se
 * calcula acumulando las transformaciones de sus padres.
 */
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

    void set_name(std::string name)
    {
        name_ = std::move(name);
    }

    const std::string& get_name() const
    {
        return name_;
    }

    /**
     * @brief Crea un nodo hijo y mantiene su propiedad dentro del grafo
     */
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

    /**
     * @brief Elimina un hijo directo del nodo
     */
    bool remove_child(Node* child)
    {
        const auto child_position = std::find_if(
            children_.begin(),
            children_.end(),
            [child](const std::unique_ptr<Node>& current)
            {
                return current.get() == child;
            }
        );

        if (child_position == children_.end())
            return false;

        children_.erase(child_position);
        return true;
    }

    /**
     * @brief Cambia el padre conservando la propiedad unica del nodo
     */
    bool set_parent(Node& new_parent)
    {
        if (parent_ == &new_parent)
            return true;

        if (!parent_)
            return false;

        for (const Node* current = &new_parent; current; current = current->parent_)
        {
            if (current == this)
                return false;
        }

        const auto child_position = std::find_if(
            parent_->children_.begin(),
            parent_->children_.end(),
            [this](const std::unique_ptr<Node>& current)
            {
                return current.get() == this;
            }
        );

        if (child_position == parent_->children_.end())
            return false;

        std::unique_ptr<Node> node = std::move(*child_position);
        parent_->children_.erase(child_position);
        node->parent_ = &new_parent;
        new_parent.children_.push_back(std::move(node));
        return true;
    }

    /**
     * @brief Devuelve la transformacion local del nodo
     */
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

    /**
     * @brief Devuelve la transformacion global acumulando los padres
     */
    glm::mat4 get_uniform_matrix() const
    {
        const glm::mat4 local_matrix = get_local_matrix();
        return parent_ ? parent_->get_uniform_matrix() * local_matrix : local_matrix;
    }

    /**
     * @brief Devuelve la posicion global del nodo
     */
    glm::vec3 get_world_position() const
    {
        return glm::vec3(get_uniform_matrix()[3]);
    }

    /**
     * @brief Ajusta la posicion global conservando la jerarquia
     */
    void set_world_position(const glm::vec3& world_position)
    {
        if (!parent_)
        {
            position = world_position;
            return;
        }

        position = glm::vec3(
            glm::inverse(parent_->get_uniform_matrix()) *
            glm::vec4(world_position, 1.f)
        );
    }

    const Node* get_parent() const
    {
        return parent_;
    }

    Node* get_parent()
    {
        return parent_;
    }

    /**
     * @brief Busca un nodo por nombre dentro de esta rama
     */
    Node* find_node(const std::string& name)
    {
        if (name_ == name)
            return this;

        for (const std::unique_ptr<Node>& child : children_)
        {
            Node* result = child->find_node(name);
            if (result)
                return result;
        }

        return nullptr;
    }

    const Node* find_node(const std::string& name) const
    {
        if (name_ == name)
            return this;

        for (const std::unique_ptr<Node>& child : children_)
        {
            const Node* result = child->find_node(name);
            if (result)
                return result;
        }

        return nullptr;
    }

    const std::vector<std::unique_ptr<Node>>& get_children() const
    {
        return children_;
    }

private:
    std::string name_;
    Node* parent_ = nullptr;
    std::vector<std::unique_ptr<Node>> children_;
};
