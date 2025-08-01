// VFile.cpp
#include "VFile.h"
#include <iostream>
#include <iomanip> // for std::put_time
#include <sstream>

using namespace std;

VFile::VFile(const string& name)
    : VNode(name) {}

bool VFile::isDirectory() const {
    return false;
}

void VFile::write(const string& data) {
    content = data;
    modifiedTime = std::time(nullptr);  // Update modified timestamp
}

string VFile::read() const {
    return content;
}

void VFile::print(int indent) const {
    string prefix(indent, ' ');
    cout << prefix << "📄 " << name << "\n";
}

void VFile::stat() const {
    std::cout << "Name: " << name << "\n";
    std::cout << "Type: File\n";

    std::tm* created = std::localtime(&createdTime);
    std::tm* modified = std::localtime(&modifiedTime);

    std::cout << "Created:   " << std::put_time(created, "%Y-%m-%d %H:%M:%S") << "\n";
    std::cout << "Modified:  " << std::put_time(modified, "%Y-%m-%d %H:%M:%S") << "\n";
}
