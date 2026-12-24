#include "Command.hpp"

int main() {
    Command cmd;
    cmd.init();
    std::string line;
    while(std::getline(std::cin, line)) {
        if(!line.empty() && line.back() == '\r') line.pop_back();
        if(!cmd.run_command(line)) break;
    }
    return 0;
}