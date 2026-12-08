#include <print>
#include <fstream>

const std::string program = "roygbv";
int distance = 0;

void calculateDistance(std::ifstream& input) {
    int idx = 0;
    std::string line;
    std::getline(input, line);

    for(size_t i = 0; i < line.size(); i++) {
        if (program[idx] == line[i]) {
            distance += 6;
            continue;
        }

        while (program[idx] != line[i]) {
            idx++;
            distance++;
            if (idx > 5) {
                idx = 0;
            }
        }
    }
}
int main(int argc, char** argv){
    if (argc != 2) {
        std::println(stderr, "Usage: solution <input file>");
        return 1;
    }

    std::ifstream input(argv[1], std::ios_base::in);
    if(!input.is_open()){
        std::println(stderr, "failed to open input.txt");
        return 1;
    }

    calculateDistance(input);

    std::println("Distance travelled = {}", distance);
}
