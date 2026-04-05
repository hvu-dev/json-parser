#include <string>
#include <variant>
#include <vector>

enum TokenType {
    OPEN_CUR_BRACKET,
    CLOSE_CUR_BRACKET,
    OPEN_SQR_BRACKET,
    CLOSE_SQR_BRACKET,
    COLON,
    COMMA,

    NONE,
    TRUE,
    FALSE,
    STRING,
    NUMBER_INT,
    NUMBER_DECIMAL,
    END_OF_FILE
};

typedef std::variant<bool, int, double, std::string, std::monostate> TokenValue;

struct Token {
    TokenType type;
    TokenValue value;
};

class Lexer {
   public:
    Lexer();
    std::vector<Token> process(const std::string &content);

   private:
    int start_;
    int currentPos_;
    std::string content_;
    std::vector<Token> tokens_;

    // void reset();
    bool isAtEOF() const;
    bool isNumber(const char &c) const;
    bool isAlphabet(const char &c) const;
    char peek() const;
    char peekNext() const;
    char advance();

    void addToken(TokenType type);
    void addToken(TokenType type, TokenValue value);
    void scanString();
    void scanNumber();
    void scanBuiltInValue();
};
