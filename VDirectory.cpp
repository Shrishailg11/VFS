// VDirectory.cpp
#include "VDirectory.h"
#include <iostream>
#include <iomanip> // for std::put_time
#include <sstream>
#include <algorithm>

using namespace std;

VDirectory::VDirectory(const string& name, VDirectory* parent)
    : VNode(name), parent(parent) {}

bool VDirectory::isDirectory() const {
    return true;
}

void VDirectory::addChild(shared_ptr<VNode> node) {
    children.push_back(node);
}

shared_ptr<VNode> VDirectory::getChild(const string& name) const {
    for (const auto& child : children) {
        if (child->getName() == name) {
            return child;
        }
    }
    return nullptr;
}

shared_ptr<VDirectory> VDirectory::getParent() const {
    return parent;
}

//This returns const childern vector, which can not be modified and to delete we need to modify, to do that we have below a function with same name
const vector<shared_ptr<VNode>>& VDirectory::getChildren() const {
    return children;
}

// New modifiable version
std::vector<std::shared_ptr<VNode>>& VDirectory::getChildren() {
    return children;
}


void VDirectory::print(int indent) const {
    string prefix(indent, ' ');
    cout << prefix << "📁 " << name << "\n";

    for (const auto& child : children) {
        child->print(indent + 2);
    }
}

void VDirectory::stat() const {
    std::cout << "Name: " << name << "\n";
    std::cout << "Type: Directory\n";

    std::tm* created = std::localtime(&createdTime);
    std::tm* modified = std::localtime(&modifiedTime);

    std::cout << "Created:   " << std::put_time(created, "%Y-%m-%d %H:%M:%S") << "\n";
    std::cout << "Modified:  " << std::put_time(modified, "%Y-%m-%d %H:%M:%S") << "\n";
}

//to delete
bool VDirectory::removeChild(const std::string& name) {
    auto& children = this->children;
    auto it = std::remove_if(children.begin(), children.end(), [&](const std::shared_ptr<VNode>& child) {
        return child->getName() == name;
    });

    if (it != children.end()) {
        children.erase(it, children.end());  // Actually delete
        return true;
    }

    return false;
}
