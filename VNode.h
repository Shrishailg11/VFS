// VNode.h
#pragma once
#include <string>
#include <ctime>
using namespace std;

class VNode {
protected:
    string name;
    time_t createdTime;
    time_t modifiedTime;

public:
    VNode(const string& name)
        : name(name), createdTime(time(nullptr)), modifiedTime(createdTime) {}

    virtual ~VNode() = default;

    string getName() const {
        return name;
    }

    virtual bool isDirectory() const = 0;
    virtual void print(int indent = 0) const = 0;

    virtual void stat() const = 0;

    void setName(const std::string& newName) {
        name = newName;
        modifiedTime = std::time(nullptr);  // Optional: update modified time on rename
    }


};
