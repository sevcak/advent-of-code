#include <fstream>
#include <print>
#include <string>

constexpr std::string colors = "roygbv";

bool can_print_barcode(std::string instructions, const std::string &barcode)
{
    if (instructions == "") {
        return false;
    }
    while (instructions.size() < barcode.size()) {
       instructions.append(instructions);
    }

    for (std::size_t i = 0; i < barcode.size(); i++) {
        if (barcode[i] != '?' && barcode[i] != instructions[i]) {
            return false;
        }
    }

    return true;
}

int min_instr_rec(std::string &prefix, const std::string &barcode, std::size_t &running_best)
{
    if (prefix.size() >= running_best) {
        return prefix.size();
    }
    if (can_print_barcode(prefix, barcode)) {
        running_best = prefix.size();
        return prefix.size();
    }

    int best_instructions = barcode.size();

    const char c = barcode[prefix.size()];
    const std::string &options = c == '?' ? colors : std::string{ c };

    for (const char opt : options) {
        prefix.push_back(opt);

        best_instructions = std::min(best_instructions, min_instr_rec(prefix, barcode, running_best));

        prefix.pop_back();
    }

    return best_instructions;
}

int minimum_instructions(const std::string &barcode)
{
    std::string prefix = "";
    std::size_t running_best = barcode.size();

    return min_instr_rec(prefix, barcode, running_best);
}

int solve(std::istream &infile)
{
    int total = 0;

    for (std::string barcode; std::getline(infile, barcode);) {
        auto min_instructions = minimum_instructions(barcode);
        std::println("Can print the barcode {} with a minimum of {} instructions.",
            barcode, min_instructions);
        total += min_instructions;
    }

    return total;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        std::println(stderr, "Input file not specified.");
        return EXIT_FAILURE;
    }
    std::ifstream infile{ argv[1] };
    if (!infile) {
        std::println(stderr, "Cannot open {}.", argv[1]);
        return EXIT_FAILURE;
    }

    auto answer = solve(infile);

    std::println("{}", answer);
}