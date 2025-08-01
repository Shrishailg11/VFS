// VFSManager.cpp
#include "VFSManager.h"
#include "VFile.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <bits/stdc++.h>

VFSManager* VFSManager::instance = nullptr;

// Constructor — sets up root and sets currentDir to root
VFSManager::VFSManager() {
    root = std::make_shared<VDirectory>("/");
    currentDir = root;
}

// Singleton accessor
VFSManager* VFSManager::getInstance() {
    if (!instance)
        instance = new VFSManager();
    return instance;
}

// mkdir <name> — create a new directory inside currentDir
void VFSManager::mkdir(const std::string& name) {
    if (currentDir->getChild(name)) {
        std::cout << "Directory or file with that name already exists.\n";
        return;
    }

    std::shared_ptr<VNode> dir = std::make_shared<VDirectory>(name, currentDir.get());
    currentDir->addChild(dir);
}

// touch <name> — create a new empty file
void VFSManager::touch(const std::string& name) {
    if (currentDir->getChild(name)) {
        std::cout << "Directory or file with that name already exists.\n";
        return;
    }

    std::shared_ptr<VNode> file = std::make_shared<VFile>(name);
    currentDir->addChild(file);
}

// ls — list contents of current directory
void VFSManager::ls() const {
    for (const auto& child : currentDir->getChildren()) {
        std::cout << (child->isDirectory() ? "📁 " : "📄 ") << child->getName() << "\n";
    }
}

// pwd — print the full path from root to currentDir
void VFSManager::pwd() const {
    std::vector<std::string> path;
    shared_ptr<VDirectory> dir = currentDir;  // ✅ Correct


    while (dir != nullptr) {
        path.push_back(dir->getName());
        dir = dir->getParent();
    }

    for (auto it = path.rbegin(); it != path.rend(); ++it) {
        std::cout << "/" << *it;
    }
    std::cout << "\n";
}

// cd <name> — change current directory
void VFSManager::cd(const std::string& name) {
    if (name == "..") {
        if (currentDir->getParent() != nullptr)
            currentDir = currentDir->getParent();
        return;
    }

    std::shared_ptr<VNode> target = currentDir->getChild(name);
    if (target && target->isDirectory()) {
        currentDir = dynamic_pointer_cast<VDirectory>(target);
    } else {
        std::cout << "No such directory.\n";
    }
}


//write fileName.txt content - writes into file
void VFSManager::write(const std::string& filename, const std::string& data) {
    auto node = currentDir->getChild(filename);
    if (!node || node->isDirectory()) {
        std::cout << "File not found or is a directory.\n";
        return;
    }

    VFile* file = dynamic_cast<VFile*>(node.get());
    file->write(data);
}

// read file.txt - gives the content from the file
void VFSManager::read(const std::string& filename) {
    auto node = currentDir->getChild(filename);
    if (!node || node->isDirectory()) {
        std::cout << "File not found or is a directory.\n";
        return;
    }

    VFile* file = dynamic_cast<VFile*>(node.get());
    std::cout << file->read() << "\n";
}

//rm filename - to remove the file
void VFSManager::rm(const std::string& name) {
    auto& children = currentDir->getChildren();

    for (auto it = children.begin(); it != children.end(); ++it) {
        if ((*it)->getName() == name) {
            children.erase(it);
            std::cout << "Deleted: " << name << "\n";
            return;
        }
    }

    std::cout << "No such file or directory.\n";
}

void VFSManager::stat(const std::string& name) {
    auto node = currentDir->getChild(name);
    if (!node) {
        std::cout << "No such file or directory.\n";
        return;
    }
    node->stat();
}

//To delete everything / clean the disk
void VFSManager::format() {
    // Wipe everything by creating a new root
    root = std::make_shared<VDirectory>("/");
    currentDir = root;

    std::cout << "File system formatted successfully.\n";
}

//To rename a given file/directory
void VFSManager::rename(const std::string& oldName, const std::string& newName) {
    auto children = currentDir->getChildren();
    
    for (auto& child : children) {
        if (child->getName() == oldName) {
            // Check if newName already exists
            if (currentDir->getChild(newName)) {
                std::cout << "Error: A file or directory with name \"" << newName << "\" already exists.\n";
                return;
            }

            child->setName(newName);
            std::cout << "Renamed \"" << oldName << "\" to \"" << newName << "\".\n";
            return;
        }
    }

    std::cout << "Error: \"" << oldName << "\" not found.\n";
}

//save and load

void VFSManager::save(const std::string& filename) {
    std::ofstream outFile(filename);
    if (!outFile) {
        std::cout << "Error: Could not open file for writing.\n";
        return;
    }

    std::function<void(std::shared_ptr<VNode>, const std::string&)> dfs;
    dfs = [&](std::shared_ptr<VNode> node, const std::string& path) {
        if (node->isDirectory()) {
            outFile << "DIR:" << path << "\n";
            auto dir = std::dynamic_pointer_cast<VDirectory>(node);
            for (const auto& child : dir->getChildren()) {
                dfs(child, path + "/" + child->getName());
            }
        } else {
            outFile << "FILE:" << path << "\n";
        }
    };

    dfs(root, "/root");
    outFile.close();

    std::cout << "VFS saved to '" << filename << "'\n";
}

void VFSManager::load(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cout << "Error: Could not open file for reading.\n";
        return;
    }

    // Reset to fresh root
    root = std::make_shared<VDirectory>("root");
    currentDir = root;

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string type, fullPath;
        std::getline(iss, type, ':');
        std::getline(iss, fullPath);

        std::vector<std::string> parts;
        std::stringstream ss(fullPath);
        std::string part;
        while (std::getline(ss, part, '/')) {
            if (!part.empty()) parts.push_back(part);
        }

        VDirectory* dir = root.get();
        for (size_t i = 1; i < parts.size(); ++i) {
            auto child = dir->getChild(parts[i]);
            if (!child) {
                if (i == parts.size() - 1 && type == "FILE") {
                    dir->addChild(std::make_shared<VFile>(parts[i]));
                } else {
                    auto newDir = std::make_shared<VDirectory>(parts[i], dir);
                    dir->addChild(newDir);
                    dir = newDir.get();
                }
            } else if (child->isDirectory()) {
                dir = static_cast<VDirectory*>(child.get());
            }
        }
    }

    inFile.close();
    std::cout << "VFS loaded from '" << filename << "'\n";
}

void VFSManager::search(const std::string& name) {
    std::function<void(std::shared_ptr<VNode>, std::string)> dfs;
    dfs = [&](std::shared_ptr<VNode> node, std::string path) {
        if (node->getName() == name) {
            std::cout << path << "\n";
        }

        if (node->isDirectory()) {
            auto dir = std::dynamic_pointer_cast<VDirectory>(node);
            for (const auto& child : dir->getChildren()) {
                dfs(child, path + "/" + child->getName());
            }
        }
    };

    dfs(root,"/root");
}

// Debug helper — prints entire file system tree
// void VFSManager::printTree() {
//     root->print();
// }


void VFSManager::printTree() {
    std::function<void(std::shared_ptr<VNode>, std::string, bool)> dfs;
    dfs = [&](std::shared_ptr<VNode> node, std::string indent, bool isLast) {
        std::cout << indent;

        if (isLast) {
            std::cout << "`-- ";
            indent += "    ";
        } else {
            std::cout << "|-- ";
            indent += "|   ";
        }

        std::cout << node->getName() << "\n";

        if (node->isDirectory()) {
            auto dir = std::dynamic_pointer_cast<VDirectory>(node);
            const auto& children = dir->getChildren();
            for (size_t i = 0; i < children.size(); ++i) {
                dfs(children[i], indent, i == children.size() - 1);
            }
        }
    };

    dfs(root, "", true);
}


std::shared_ptr<VNode> deepCopy(std::shared_ptr<VNode> node, VDirectory* newParent) {
    if (node->isDirectory()) {
        auto dir = std::make_shared<VDirectory>(node->getName(), newParent);
        auto originalDir = std::dynamic_pointer_cast<VDirectory>(node);
        for (const auto& child : originalDir->getChildren()) {
            dir->addChild(deepCopy(child, dir.get()));
        }
        return dir;
    } else {
        return std::make_shared<VFile>(node->getName());
    }
}


std::shared_ptr<VNode> VFSManager::getNodeByPath(const std::string& path) {
    if (path == "/root") return root;

    std::stringstream ss(path);
    std::string segment;
    std::vector<std::string> parts;

    while (std::getline(ss, segment, '/')) {
        if (!segment.empty()) parts.push_back(segment);
    }

    std::shared_ptr<VNode> current = root;
    for (size_t i = 1; i < parts.size(); ++i) {
        if (!current->isDirectory()) return nullptr;

        auto dir = std::dynamic_pointer_cast<VDirectory>(current);
        auto child = dir->getChild(parts[i]);
        if (!child) return nullptr;

        current = child;
    }

    return current;
}


void VFSManager::copy(const std::string& srcPath, const std::string& destPath) {
    auto src = getNodeByPath(srcPath);
    auto dest = getNodeByPath(destPath);

    if (!src) {
        std::cout << "Error: Source path not found\n";
        return;
    }

    if (!dest || !dest->isDirectory()) {
        std::cout << "Error: Destination must be a directory\n";
        return;
    }

    auto destDir = std::dynamic_pointer_cast<VDirectory>(dest);

    // Avoid overwriting
    if (destDir->getChild(src->getName())) {
        std::cout << "Error: Destination already contains an item named '" << src->getName() << "'\n";
        return;
    }

    auto copyNode = deepCopy(src, destDir.get());
    destDir->addChild(copyNode);

    std::cout << "Copied '" << srcPath << "' to '" << destPath << "'\n";
}
