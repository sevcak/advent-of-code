#include <fstream>
#include <print>
#include <string>

int can_print_barcode(int instr_length, const std::string &barcode)
{
    std::string repeat_classes(instr_length, '?');

    for (std::size_t i = 0; i < barcode.size(); i++) {
        if (barcode[i] == '?') {
            continue;
        }

        char &cls = repeat_classes[i % instr_length];
        if (cls == '?') {
            cls = barcode[i];
        } else if (cls != barcode[i]) {
            return false;
        }
    }

    return true;
}

int minimum_instructions(const std::string &barcode)
{
    for (std::size_t instr_len = 1; instr_len < barcode.size(); instr_len++) {
        if (can_print_barcode(instr_len, barcode)) {
            return instr_len;
        }
    }

    return barcode.size();
}

int solve(std::string &barcode)
{
    auto min_instructions = minimum_instructions(barcode);
    std::println("Can print the barcode {} with a minimum of {} instructions.",
        barcode, min_instructions);

    return min_instructions;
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

    std::string input{ std::istreambuf_iterator<char>(infile), {} };
    std::erase(input, '\n');
    auto answer = solve(input);

    std::println("{}", answer);
}