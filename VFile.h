// VFile.h
#pragma once
#include "VNode.h"
using namespace std;

class VFile : public VNode {
private:
    string content;

public:
    VFile(const string& name);

    bool isDirectory() const override;

    void write(const string& data);
    string read() const;

    void stat() const override;

    void print(int indent = 0) const override;
};
