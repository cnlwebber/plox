#include <iostream>

#include "Scanner.hpp"
#include "Token.hpp"
#include "Value.hpp"
#include "Diagnostics.hpp"

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <cctype>
#include <unordered_map>

namespace plox
{
	auto Scanner::scan_token() -> void
	{
		// consumes next character
		switch (char const c = advance())
		{
		case '(':
			add_token(token_type::LEFT_PAREN);
			break;
		case ')':
			add_token(token_type::RIGHT_PAREN);
			break;
		case '{':
			add_token(token_type::LEFT_BRACE);
			break;
		case '}':
			add_token(token_type::RIGHT_BRACE);
			break;
		case ',':
			add_token(token_type::COMMA);
			break;
		case '.':
			add_token(token_type::DOT);
			break;
		case '-':
			add_token(token_type::MINUS);
			break;
		case '+':
			add_token(token_type::PLUS);
			break;
		case ';':
			add_token(token_type::SEMICOLON);
			break;
		case '*':
			add_token(token_type::STAR);
			break;

		case '!':
			add_token(match('=') ? token_type::BANG_EQUAL : token_type::BANG);
			break;
		case '=':
			add_token(match('=') ? token_type::EQUAL_EQUAL : token_type::EQUAL);
			break;
		case '<':
			add_token(match('=') ? token_type::LESS_EQUAL : token_type::LESS);
			break;
		case '>':
			add_token(match('=') ? token_type::GREATER_EQUAL : token_type::GREATER);
			break;

		case '/':
			if (match('/'))
			{
				while (!at_end() && peek() != '\n') advance();
			}
			else
			{
				add_token(token_type::SLASH);
			}
			break;

		case ' ':
		case '\r':
		case '\t':
			break;

		case '\n':
			m_line++;
			break;

		case '"':
			string();
			break;

		default:
			if (std::isdigit(static_cast<unsigned char>(c)))
			{
				number();
			}
			else if (std::isalpha(static_cast<unsigned char>(c)))
			{
				identifier();
			}
			else
			{
				std::cerr << report_diagnostic(Diagnostic{ .line = this->m_line, .message = "Unexpected character." });
			}
		}
	}

	// consumes next character if it's a match
	auto Scanner::match(const char& c) -> bool
	{
		if (at_end()) return false;
		if (m_source.at(m_current) != c) return false;

		m_current++;
		return true;
	}

	// peeks at next character, non-consuming
	auto Scanner::peek() const -> char
	{
		if (at_end()) return '\0';
		return m_source.at(m_current);
	}

	// peeks at character after next, non-consuming
	auto Scanner::peek_ahead() const -> char
	{
		if (m_current + 1 >= m_source.length()) return '\0';
		return m_source.at(m_current + 1);
	}

	auto Scanner::string() -> void
	{
		while (!at_end() && peek() != '"')
		{
			if (peek() == '\n') m_line++;
			advance();
		}

		if (at_end())
		{
			std::cerr << report_diagnostic(Diagnostic{ .line = m_line, .message = "Unterminated string" });
			return;
		}

		// closing "
		advance();

		// trim quotations
		add_token(token_type::STRING, m_source.substr(m_start + 1, m_current - m_start - 1));
	}

	auto Scanner::identifier() -> void
	{
		// avoids [bugprone-throwing-static-initialization]
		static const std::unordered_map<std::string_view, token_type> keywords = {
			{"and", token_type::AND},
			{"class", token_type::CLASS},
			{"else", token_type::ELSE},
			{"false", token_type::FALSE},
			{"for", token_type::FOR},
			{"fun", token_type::FUN},
			{"if", token_type::IF},
			{"nil", token_type::NIL},
			{"or", token_type::OR},
			{"print", token_type::PRINT},
			{"return", token_type::RETURN},
			{"super", token_type::SUPER},
			{"this", token_type::THIS},
			{"true", token_type::TRUE},
			{"var", token_type::VAR},
			{"while", token_type::WHILE}
		};

		while (!at_end() && std::isalnum(static_cast<unsigned char>(peek()))) advance();

		// https://stackoverflow.com/questions/46032307/how-to-efficiently-get-a-string-view-for-a-substring-of-stdstring
		const std::string_view text = std::string_view(m_source).substr(m_start, m_current - m_start);

		// if it's a found in the map add resulting keyword token, otherwise it must be an identifier
		const auto it = keywords.find(text);
		add_token(it != keywords.end() ? it->second : token_type::IDENTIFIER);
	}

	// adds tokens (literal is either std::variant literal or std::nullopt)
	auto Scanner::add_token(const token_type type, const std::optional<literal>& the_literal) -> void
	{
		const std::string text = m_source.substr(m_start, m_current - m_start);
		m_tokens.emplace_back(type, text, the_literal, m_line);
	}

	Scanner::Scanner(std::string source) : m_source(std::move(source)), m_start(0), m_current(0), m_line(1)
	{
	}

	auto Scanner::scan_tokens() -> void
	{
		while (!at_end())
		{
			m_start = m_current;
			scan_token();
		}
		// changed literal parameter for Token to pass by value so that it can accept the r-value "std::nullopt" and move it (will always store value)
		m_tokens.emplace_back(token_type::END_OF_FILE, "", std::nullopt, m_line);
	}
}
