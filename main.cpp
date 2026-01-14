#include <iostream>
#include <string>
#include <map>
#include <set>
#include <sstream>

using namespace std;

class Directory {
public:
    string name;
    Directory* parent;
    map<string, Directory*> subdirs;
    set<string> files;

    Directory(string name, Directory* parent = nullptr) {
        this->name = name;
        this->parent = parent;
    }
};

int main() {
    Directory* root = new Directory("/");
    Directory* current = root;

    string line;

    while (true) {
        cout << current->name << " > ";
        getline(cin, line);

        stringstream ss(line);
        string command, arg;
        ss >> command >> arg;

        if (command == "mkdir") {
            if (arg.empty()) {
                cout << "Nome do diretório não informado\n";
            } else if (current->subdirs.count(arg)) {
                cout << "Diretório já existe\n";
            } else {
                current->subdirs[arg] = new Directory(arg, current);
            }
        }

        else if (command == "ls") {
            for (auto& d : current->subdirs)
                cout << d.first << "/  ";
            for (auto& f : current->files)
                cout << f << "  ";
            cout << endl;
        }

        else if (command == "cd") {
            if (arg == "..") {
                if (current->parent)
                    current = current->parent;
            } else if (current->subdirs.count(arg)) {
                current = current->subdirs[arg];
            } else {
                cout << "Diretório não encontrado\n";
            }
        }

        else if (command == "touch") {
            if (arg.empty()) {
                cout << "Nome do arquivo não informado\n";
            } else if (current->files.count(arg)) {
                cout << "Arquivo já existe\n";
            } else {
                current->files.insert(arg);
            }
        }

        else if (command == "rm") {
            if (current->files.erase(arg)) {
                // arquivo removido
            } else if (current->subdirs.count(arg)) {
                if (current->subdirs[arg]->subdirs.empty() &&
                    current->subdirs[arg]->files.empty()) {
                    delete current->subdirs[arg];
                    current->subdirs.erase(arg);
                } else {
                    cout << "Diretório não está vazio\n";
                }
            } else {
                cout << "Arquivo ou diretorio nao encontrado\n";
            }
        }

        else if (command == "exit") {
            break;
        }

        else {
            cout << "Comando invalido\n";
        }
    }

    return 0;
}
