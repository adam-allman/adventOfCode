#include <numeric>
#include <print>
#include <fstream>
#include <unordered_map>
#include <ranges>
#include <vector>
#include <algorithm>

std::unordered_map<int, int> values;
std::vector<int> leastFrequent;

/* 
 * Went for a generic templatised solution, but couldn't find an intelligent way to do it.
 * Opted for ranges and folding, which is less readable, but more modern and idiomatic...
 *
template <typename Container>
int multiplyVals(Container vals) {
    return std::accumulate(vals.begin(), vals.end(),
        1, [](int runningVal, std::pair<int, int> newPair){
            return runningVal * newPair.first;
        });
}
*/

void findCommonIDs(std::ifstream& input) {
    std::string line;
    while(std::getline(input, line)) {
        values[std::stoi(line)]++;
    }

    auto it = values.begin();
    int minimum = INT_MAX;
    int target = 0;
    while (values.size() > 3) {
        if (it == values.end()){
            std::println("Eliminating {}", target);
            if (leastFrequent.size() < 3) {
                leastFrequent.push_back(target);
            }
            values.erase(target);
            minimum = INT_MAX;
            it = values.begin();
        }

        if(it->second < minimum) {
            target = it->first;
            minimum = it->second;
        }
        ++it;
    }
}

int main(int argc, char** argv){
    if (argc != 2) {
        std::println(stderr, "Usage: solution <input file>");
        return 1;
    }

    std::ifstream input(argv[1]);
    if(!input.is_open()){
        std::println(stderr, "failed to open input.txt");
        return 1;
    }

    findCommonIDs(input);

    int mostCommon = std::ranges::fold_left(values | std::views::keys, 1LL, std::multiplies<>{});
    int leastCommon = std::ranges::fold_left(leastFrequent, 1LL, std::multiplies<>{});

    input.close();

    std::println("Most common answer: {}", mostCommon);
    std::println("Least common answer: {}", leastCommon);


    return 0;
}
