// main.cpp
#include <iostream>
#include <sstream>
#include <vector>
#include "VFSManager.h"
using namespace std;

void showHelp() {
    cout << "Available commands:\n";
    cout << "  mkdir <dir_name>    - Create a new directory\n";
    cout << "  touch <file_name>   - Create a new file\n";
    cout << "  ls                  - List contents of current directory\n";
    cout << "  cd <dir_name>       - Change directory (.. to go up)\n";
    cout << "  pwd                 - Print working directory\n";
    cout << "  tree                - Show full file system tree\n";
    cout << "  write               - To write into any file\n";
    cout << "  read                - To read from any file\n";
    cout << "  stat                - check the metadata of file\n";
    cout << "  rename              - To rename file\n";
    cout << "  delete              - Delete the files\n";
    cout << "  save                - Save the file structure\n";
    cout << "  load                - Load the structure recursively";
    cout << "  help                - Show this help message\n";
    cout << "  exit                - Quit the program\n";
    cout << "\n";
}

// Utility to split a command line into tokens
vector<string> tokenize(const string& line) {
    stringstream ss(line);
    string token;
    vector<string> tokens;
    while (ss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int main() {
    VFSManager* fs = VFSManager::getInstance();

    cout << "Welcome to Virtual File System Shell (type 'help' for commands)\n";

    string input;
    while (true) {
        cout << "VFS> ";
        getline(cin, input);

        if (input.empty()) continue;

        vector<string> tokens = tokenize(input);
        string cmd = tokens[0];

        if (cmd == "exit") break;
        else if (cmd == "help") showHelp();
        else if (cmd == "mkdir") {
            if (tokens.size() < 2) cout << "Usage: mkdir <name>\n";
            else fs->mkdir(tokens[1]);
        }
        else if (cmd == "touch") {
            if (tokens.size() < 2) std::cout << "Usage: touch <name>\n";
            else fs->touch(tokens[1]);
        }
        else if (cmd == "ls") {
            fs->ls();
        }
        else if (cmd == "cd") {
            if (tokens.size() < 2) cout << "Usage: cd <directory>\n";
            else fs->cd(tokens[1]);
        }
        else if (cmd == "pwd") {
            fs->pwd();
        }
        else if (cmd == "tree") {
            fs->printTree();
        }
        else if (cmd == "write") {
            if (tokens.size() < 3) {
                std::cout << "Usage: write <filename> <data>\n";
            } else {
                std::string filename = tokens[1];
                std::string data = input.substr(input.find(filename) + filename.size() + 1);
                fs->write(filename, data);
            }
        }
        else if (cmd == "read") {
            if (tokens.size() < 2) {
                std::cout << "Usage: read <filename>\n";
            } else {
                fs->read(tokens[1]);
            }
        }
        else if (cmd == "rm") {
            if (tokens.size() < 2) {
                std::cout << "Usage: rm <name>\n";
            } else {
                fs->rm(tokens[1]);
            }
        }
        else if(cmd == "stat")
        {
            if(tokens.size() < 2)
            {
                cout << "Usage: stat <name>\n";
            }
            else{
                fs->stat(tokens[1]);
            }
        }
        else if (cmd == "format") {
            fs->format();
        }
        else if (cmd == "rename") {
        if (tokens.size() != 3) {
            std::cout << "Usage: rename <old_name> <new_name>\n";
        } else {
            fs->rename(tokens[1], tokens[2]);
        }
    }

    else if (cmd == "save") {
        if (tokens.size() != 2) {
            std::cout << "Usage: save <filename>\n";
        } else {
            fs->save(tokens[1]);
        }
    }

    else if (cmd == "load") {
        if (tokens.size() != 2) {
            std::cout << "Usage: load <filename>\n";
        } else {
            fs->load(tokens[1]);
        }
    }

    else if (cmd == "search") {
        if (tokens.size() != 2) {
            std::cout << "Usage: search <name>\n";
        } else {
            fs->search(tokens[1]);
        }
    }

    else if (cmd == "copy") {
        if (tokens.size() != 3) {
            std::cout << "Usage: copy <src_path> <dest_path>\n";
        } else {
            fs->copy(tokens[1], tokens[2]);
        }
    }





        else {
            cout << "Unknown command. Type 'help' for a list of commands.\n";
        }
    }

    cout << "Exiting Virtual File System Shell. Goodbye!\n";
    return 0;
}
