#include "package_bst.hpp"

PackageBST::PackageBST() {
    root = nullptr;
}
PackageBST::Node* PackageBST::findNode(Node* node, const std::string& id) const {
    while (node != nullptr) {
        if (id == node->data.package_id) {
            return node;
        }
        else if (id < node->data.package_id) {
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    return nullptr;
}

bool PackageBST::insert(const Package& pkg) {
    if (pkg.package_id.empty()) {
        return false;
    }

    if (root == nullptr) {
        root = new Node{pkg, nullptr, nullptr};
        return true;
    }

    Node* current = root;

    while (current != nullptr) {
        if (pkg.package_id == current->data.package_id) {
            return false;
        }

        if (pkg.package_id < current->data.package_id) {
            if (current->left == nullptr) {
                current->left = new Node{pkg, nullptr, nullptr};
                return true;
            }
            current = current->left;
        }
        else {
            if (current->right == nullptr) {
                current->right = new Node{pkg, nullptr, nullptr};
                return true;
            }
            current = current->right;
        }
    }

    return false;
}

bool PackageBST::exists(const std::string& id) const {
    if (findNode(root, id) != nullptr) {
        return true;
    }
    return false;
}

std::string PackageBST::getDestination(const std::string& id) const {
    Node* node = findNode(root, id);

    if (node == nullptr) {
        return "";
    }

    return node->data.destination;
}

PackageBST::Node* PackageBST::findMin(Node* node) const {
    if (node == nullptr) {
        return nullptr;
    }

    while (node->left != nullptr) {
        node = node->left;
    }

    return node;
}

PackageBST::Node* PackageBST::removeNode(Node* node, const std::string& id) {
    if (node == nullptr) {
        return nullptr;
    }

    if (id < node->data.package_id) {
        node->left = removeNode(node->left, id);
    }
    else if (id > node->data.package_id) {
        node->right = removeNode(node->right, id);
    }
    else {
        if (node->left == nullptr) {
            Node* temp = node->right;
            delete node;
            return temp;
        }

        if (node->right == nullptr) {
            Node* temp = node->left;
            delete node;
            return temp;
        }

        Node* temp = findMin(node->right);
        node->data = temp->data;
        node->right = removeNode(node->right, temp->data.package_id);
    }

    return node;
}

bool PackageBST::remove(const std::string& id) {
    if (findNode(root, id) == nullptr) {
        return false;
    }

    root = removeNode(root, id);
    return true;
}

void PackageBST::clear(Node* node) {
    if (node == nullptr) {
        return;
    }

    clear(node->left);
    clear(node->right);

    delete node;
}

PackageBST::~PackageBST() {
    clear(root);
    root = nullptr;
}

