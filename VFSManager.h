// VFSManager.h
#pragma once
#include "VDirectory.h"
#include <memory>
#include <string>
using namespace std;

class VFSManager {
private:
    shared_ptr<VDirectory> root;
    shared_ptr<VDirectory>currentDir;

    // Singleton instance
    static VFSManager* instance;

    // Private constructor
    VFSManager();

public:
    static VFSManager* getInstance();

    void mkdir(const string& name);
    void touch(const string& name);
    void ls() const;
    void pwd() const;
    void cd(const string& name);

    void write(const string&filename,const string&data);
    void read(const string&filename);

    void stat(const std::string& name);

    void format();

    void rename(const std::string& oldName, const std::string& newName);

    void rm(const std::string& name);

    void save(const std::string& filename);

    void load(const std::string& filename);

    void search(const std::string& name);

    std::shared_ptr<VNode> getNodeByPath(const std::string& path);

    void copy(const std::string& srcPath, const std::string& destPath);


    void printTree(); // debug
};
