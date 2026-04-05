#include "Parser.h"

#include <print>

Parser::Parser(const std::vector<Token> &tokens) {
    this->currentPos_ = 0;
    this->tokens_ = tokens;
}

JsonValue Parser::parse() { return parseValue(); }

JsonValue Parser::parseValue() {
    switch (peek().type) {
        case STRING:
            return std::get<std::string>(advance().value);
        case NUMBER_INT:
            return std::get<int>(advance().value);
        case NUMBER_DECIMAL:
            return std::get<double>(advance().value);
        case TRUE:
        case FALSE:
            return std::get<bool>(advance().value);
        case NONE:
            advance();
            return {};
        case OPEN_CUR_BRACKET:
            return this->parseObject();
        case OPEN_SQR_BRACKET:
            return this->parseArray();
        default:
            // Invalid
            throw "Exception";
    }
}

JsonValue Parser::parseArray() {
    consume(OPEN_SQR_BRACKET);

    JsonArray array;
    bool isFirst = true;

    while (peek().type != CLOSE_SQR_BRACKET) {
        if (!isFirst) consume(COMMA);
        JsonValue value = this->parseValue();
        array.push_back(std::make_unique<JsonValue>(std::move(value)));
        isFirst = false;
    }

    consume(CLOSE_SQR_BRACKET);

    return array;
}

JsonValue Parser::parseObject() {
    consume(OPEN_CUR_BRACKET);

    std::unordered_map<std::string, std::unique_ptr<JsonValue>> m;
    bool isFirst = true;

    while (peek().type != CLOSE_CUR_BRACKET) {
        if (!isFirst) consume(COMMA);
        Token key = consume(STRING);
        consume(COLON);
        JsonValue value = parseValue();

        m[std::get<std::string>(key.value)] =
            std::make_unique<JsonValue>(std::move(value));
        isFirst = false;
    }

    consume(CLOSE_CUR_BRACKET);

    return m;
}

Token Parser::peek() const { return this->tokens_[this->currentPos_]; }

Token Parser::peekNext() const { return this->tokens_[this->currentPos_ + 1]; }

Token Parser::advance() {
    if (!this->isAtEOF()) this->currentPos_++;

    return this->tokens_[this->currentPos_ - 1];
}

Token Parser::consume(TokenType type) {
    if (!this->isAtEOF() && this->peek().type == type) return advance();

    throw "Invalid token";
}

bool Parser::currentTokenIsType(TokenType type) {
    return this->peek().type == type;
}

bool Parser::isAtEOF() const { return this->peek().type == END_OF_FILE; }
