#pragma once
#include <glm.hpp>
#include <gtc/matrix_transform.hpp>
#include <memory>
#include <vector>

// se utiliza un grafo de escena

struct Node
{
    glm::mat4 local = glm::mat4(1.f);
    std::vector<std::unique_ptr<Node>> children;
    
    Node* add_child()
    {
        children.push_back(std::make_unique<Node>());
        return children.back().get();
    }
};
