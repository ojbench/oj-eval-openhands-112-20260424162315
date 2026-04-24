
#include <string>
#include <cstring>
#include <vector>
#include <map>
#include <functional>

using std::pair;
using std::string;
using std::vector;
using std::map;
using std::function;

namespace final {
    class arguments {
    private:
        int _argc;
        char** _argv;

        void cleanup() {
            if (_argv) {
                for (int i = 0; i < _argc; ++i) {
                    delete[] _argv[i];
                }
                delete[] _argv;
                _argv = nullptr;
                _argc = 0;
            }
        }

        void copy_from(const arguments& other) {
            _argc = other._argc;
            if (_argc > 0 && other._argv) {
                _argv = new char*[_argc];
                for (int i = 0; i < _argc; ++i) {
                    if (other._argv[i]) {
                        _argv[i] = new char[std::strlen(other._argv[i]) + 1];
                        std::strcpy(_argv[i], other._argv[i]);
                    } else {
                        _argv[i] = nullptr;
                    }
                }
            } else {
                _argv = nullptr;
            }
        }

    public:
        arguments() : _argc(0), _argv(nullptr) {}

        explicit arguments(const string& cmd) : _argc(0), _argv(nullptr) {
            vector<string> args;
            string current;
            for (char c : cmd) {
                if (c == ' ') {
                    if (!current.empty()) {
                        args.push_back(current);
                        current.clear();
                    }
                } else {
                    current += c;
                }
            }
            if (!current.empty()) {
                args.push_back(current);
            }

            if (!args.empty()) {
                _argc = static_cast<int>(args.size());
                _argv = new char*[_argc];
                for (int i = 0; i < _argc; ++i) {
                    _argv[i] = new char[args[i].length() + 1];
                    std::strcpy(_argv[i], args[i].c_str());
                }
            }
        }

        ~arguments() {
            cleanup();
        }

        arguments(const arguments& other) : _argc(0), _argv(nullptr) {
            copy_from(other);
        }

        arguments& operator=(const arguments& other) {
            if (this != &other) {
                cleanup();
                copy_from(other);
            }
            return *this;
        }

        arguments(arguments&& other) noexcept : _argc(other._argc), _argv(other._argv) {
            other._argc = 0;
            other._argv = nullptr;
        }

        arguments& operator=(arguments&& other) noexcept {
            if (this != &other) {
                cleanup();
                _argc = other._argc;
                _argv = other._argv;
                other._argc = 0;
                other._argv = nullptr;
            }
            return *this;
        }

        int argc() const { return _argc; }
        char** argv() const { return _argv; }
    };

    class shell {
    private:
        map<int, arguments> running_list;
    public:
        shell() = default;

        void run(int pid, const string& cmd, const function<void(int, char**)>& invoked) {
            running_list.emplace(pid, cmd);
            invoked(running_list[pid].argc(), running_list[pid].argv());
        }

        int subprocessExit(int pid, int return_value) {
            running_list.erase(pid);
            return return_value;
        }
        vector<int> getRunningList() const {
            vector<int> rt;
            for (auto& pair:running_list)rt.push_back(pair.first);
            return rt;
        }
    };
}
