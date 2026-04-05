#include <unordered_map>
#include <vector>

#include "Lexer.h"

struct JsonValue;

using JsonArray = std::vector<std::unique_ptr<JsonValue>>;
using JsonObject = std::unordered_map<std::string, std::unique_ptr<JsonValue>>;

enum JsonType {
    JSON_NONE,
    JSON_BOOLEAN,
    JSON_INTEGER,
    JSON_DOUBLE,
    JSON_STRING,
    JSON_ARRAY,
    JSON_OBJECT,
};

struct JsonValue {
    JsonType type;
    std::variant<
        std::monostate, bool, int, double, std::string, JsonArray, JsonObject>
        data;

    JsonValue() : type(JSON_NONE), data(std::monostate{}) {}
    JsonValue(bool v) : type(JSON_BOOLEAN), data(v) {}
    JsonValue(int v) : type(JSON_INTEGER), data(v) {}
    JsonValue(double v) : type(JSON_DOUBLE), data(v) {}
    JsonValue(const std::string &v) : type(JSON_STRING), data(v) {}
    JsonValue(JsonArray &&v) : type(JSON_ARRAY), data(std::move(v)) {}
    JsonValue(JsonObject &&v) : type(JSON_OBJECT), data(std::move(v)) {}
};

class Parser {
   public:
    Parser(const std::vector<Token> &tokens);
    JsonValue parse();

   private:
    int currentPos_;
    std::vector<Token> tokens_;

    JsonValue parseValue();
    JsonValue parseArray();
    JsonValue parseObject();

    Token peek() const;
    Token peekNext() const;
    Token advance();
    Token consume(TokenType type);

    bool currentTokenIsType(TokenType type);
    bool isAtEOF() const;
};
