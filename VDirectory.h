// VDirectory.h
#pragma once
#include "VNode.h"
#include <vector>
#include <memory>
using namespace std;

class VDirectory : public VNode {
private:
    vector<shared_ptr<VNode>> children;
    shared_ptr<VDirectory> parent;

public:
    VDirectory(const string& name, VDirectory* parent = nullptr);

    bool isDirectory() const override;

    void addChild(shared_ptr<VNode> node);
    shared_ptr<VNode> getChild(const string& name) const;
    shared_ptr<VDirectory> getParent() const;

    //readonly, can not modify the children (To delete we need to modify , so below there is another function to do that)
    const vector<shared_ptr<VNode>>& getChildren() const;  // ✅ Add this!

    // New (modifiable)
    vector<std::shared_ptr<VNode>>& getChildren();

    void stat() const override;
    
    bool removeChild(const std::string& name);


    void print(int indent = 0) const override;
};
