#include "Lexer.h"

Lexer::Lexer() {
    this->start_ = 0;
    this->currentPos_ = 0;
    this->content_ = "";
    this->tokens_ = {};
}

std::vector<Token> Lexer::process(const std::string &content) {
    this->content_ = content;

    while (!isAtEOF()) {
        this->start_ = this->currentPos_;
        char c = this->advance();
        switch (c) {
            case '\n':
            case '\r':
            case '\t':
            case ' ':
                break;
            case '{':
                this->addToken(OPEN_CUR_BRACKET);
                break;
            case '}':
                this->addToken(CLOSE_CUR_BRACKET);
                break;
            case '[':
                this->addToken(OPEN_SQR_BRACKET);
                break;
            case ']':
                this->addToken(CLOSE_SQR_BRACKET);
                break;
            case ':':
                this->addToken(COLON);
                break;
            case ',':
                this->addToken(COMMA);
                break;
            case '"':
                this->scanString();
                break;
            case 'n':
                this->scanBuiltInValue();
                break;
            case 't':
            case 'f':
                this->scanBuiltInValue();
                break;
            default:
                if (this->isNumber(c)) {
                    this->scanNumber();
                } else {
                }
                break;
        }
    }

    this->addToken(END_OF_FILE);
    return this->tokens_;
}

bool Lexer::isAtEOF() const { return this->content_[currentPos_] == '\0'; }

bool Lexer::isNumber(const char &c) const {
    if (c >= '0' && c <= '9') return true;
    return false;
}

bool Lexer::isAlphabet(const char &c) const {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) return true;
    return false;
}

char Lexer::peek() const {
    if (this->isAtEOF()) return '\0';
    return this->content_[this->currentPos_];
}

char Lexer::peekNext() const {
    if (this->isAtEOF()) return '\0';
    return this->content_[this->currentPos_ + 1];
}

char Lexer::advance() { return this->content_[this->currentPos_++]; }

void Lexer::addToken(TokenType type) {
    this->tokens_.emplace_back(Token{type, {}});
}

void Lexer::addToken(TokenType type, TokenValue value) {
    this->tokens_.emplace_back(Token{type, value});
}

void Lexer::scanString() {
    while (!this->isAtEOF() && peek() != '"') {
        this->advance();
    }

    if (isAtEOF()) {
        throw "Missing closing string '\"' character";
    }

    this->advance();

    this->addToken(
        STRING,
        this->content_.substr(
            this->start_ + 1, this->currentPos_ - this->start_ - 2
        )
    );
}

void Lexer::scanNumber() {
    bool isDecimal = false;
    while (this->isNumber(peek())) this->currentPos_++;

    if (this->peek() == '.' && this->isNumber(this->peekNext())) {
        isDecimal = true;
        this->currentPos_++;
        while (this->isNumber(peek())) this->currentPos_++;
    }

    if (isDecimal) {
        this->addToken(
            NUMBER_DECIMAL,
            std::stod(this->content_.substr(
                this->start_, this->currentPos_ - this->start_
            ))
        );
    } else {
        this->addToken(
            NUMBER_INT,
            std::stoi(this->content_.substr(
                this->start_, this->currentPos_ - this->start_
            ))
        );
    }
}

void Lexer::scanBuiltInValue() {
    while (isAlphabet(peek()) || isNumber(peek())) advance();

    std::string value =
        this->content_.substr(this->start_, this->currentPos_ - this->start_);
    if (value == "true") {
        this->addToken(TRUE, true);
    } else if (value == "false") {
        this->addToken(FALSE, false);
    } else if (value == "null") {
        this->addToken(NONE, std::monostate{});
    } else {
        std::println("Invalid value");
        return;
    }
}
