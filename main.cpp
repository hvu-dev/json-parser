#include <fstream>
#include <print>

#include "Parser.h"

void prettyPrint(const JsonValue &value, int indent = 0) {
    if (const auto *s = std::get_if<std::string>(&value.data)) {
        std::print("\"{}\"", *s);
    } else if (const auto *i = std::get_if<int>(&value.data)) {
        std::print("{}", *i);
    } else if (const auto *b = std::get_if<bool>(&value.data)) {
        std::print("{}", *b ? "true" : "false");
    } else if (const auto *d = std::get_if<double>(&value.data)) {
        std::print("{:.2f}", *d);
    } else if (const auto *arr = std::get_if<JsonArray>(&value.data)) {
        std::println("[");
        for (size_t i = 0; i < arr->size(); ++i) {
            std::print("{:>{}}", "", indent + 2);
            prettyPrint(*((*arr)[i]), indent + 2);
            if (i < arr->size() - 1) std::print(",");
            std::println("");
        }
        std::print("{:>{}}]", "", indent);
    } else if (const auto *obj = std::get_if<JsonObject>(&value.data)) {
        std::println("{{");
        size_t count = 0;
        for (const auto &[key, child] : *obj) {
            std::print("{:>{}}\"{}\": ", "", indent + 2, key);
            prettyPrint(*child, indent + 2);
            if (++count < obj->size()) std::print(",");
            std::println("");
        }
        std::print("{:>{}}}}", "", indent);
    } else {
        std::print("null");
    }

    if (indent == 0) std::println("");
}

std::string readFile(const std::string &path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return "";
    }

    return std::string(
        (std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>()
    );
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::println("Invalid number of arguments");
    }

    std::string content = readFile(argv[1]);

    Lexer lexer;
    std::vector<Token> tokens = lexer.process(content);

    Parser parser(tokens);
    prettyPrint(parser.parse());

    return 0;
}
