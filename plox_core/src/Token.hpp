
// ReSharper disable CppClangTidyClangDiagnosticPadded
#pragma once

#include "Value.hpp"

#include <cstdint>
#include <iosfwd>
#include <optional>

namespace plox
{
	// ReSharper disable CppInconsistentNaming
	enum class token_type : std::uint8_t
	{
		// single-character tokens
		LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE,
		COMMA, DOT, MINUS, PLUS, SEMICOLON, SLASH, STAR,

		// one or two character tokens
		BANG, BANG_EQUAL,
		EQUAL, EQUAL_EQUAL,
		GREATER, GREATER_EQUAL,
		LESS, LESS_EQUAL,

		// literals
		IDENTIFIER, STRING, NUMBER,

		// keywords
		AND, CLASS, ELSE, FALSE, FUN, FOR, IF, NIL, OR,
		PRINT, RETURN, SUPER, THIS, TRUE, VAR, WHILE,

		END_OF_FILE
	};

	inline const char* to_string(token_type e)
	{
		switch (e)
		{
		case token_type::LEFT_PAREN: return "LEFT_PAREN";
		case token_type::RIGHT_PAREN: return "RIGHT_PAREN";
		case token_type::LEFT_BRACE: return "LEFT_BRACE";
		case token_type::RIGHT_BRACE: return "RIGHT_BRACE";
		case token_type::COMMA: return "COMMA";
		case token_type::DOT: return "DOT";
		case token_type::MINUS: return "MINUS";
		case token_type::PLUS: return "PLUS";
		case token_type::SEMICOLON: return "SEMICOLON";
		case token_type::SLASH: return "SLASH";
		case token_type::STAR: return "STAR";
		case token_type::BANG: return "BANG";
		case token_type::BANG_EQUAL: return "BANG_EQUAL";
		case token_type::EQUAL: return "EQUAL";
		case token_type::EQUAL_EQUAL: return "EQUAL_EQUAL";
		case token_type::GREATER: return "GREATER";
		case token_type::GREATER_EQUAL: return "GREATER_EQUAL";
		case token_type::LESS: return "LESS";
		case token_type::LESS_EQUAL: return "LESS_EQUAL";
		case token_type::IDENTIFIER: return "IDENTIFIER";
		case token_type::STRING: return "STRING";
		case token_type::NUMBER: return "NUMBER";
		case token_type::AND: return "AND";
		case token_type::CLASS: return "CLASS";
		case token_type::ELSE: return "ELSE";
		case token_type::FALSE: return "FALSE";
		case token_type::FUN: return "FUN";
		case token_type::FOR: return "FOR";
		case token_type::IF: return "IF";
		case token_type::NIL: return "NIL";
		case token_type::OR: return "OR";
		case token_type::PRINT: return "PRINT";
		case token_type::RETURN: return "RETURN";
		case token_type::SUPER: return "SUPER";
		case token_type::THIS: return "THIS";
		case token_type::TRUE: return "TRUE";
		case token_type::VAR: return "VAR";
		case token_type::WHILE: return "WHILE";
		case token_type::END_OF_FILE: return "END_OF_FILE";
		default: return "unknown"; // NOLINT(clang-diagnostic-covered-switch-default)
		}
	}


	class Token
	{
		token_type m_type;
		std::string m_lexeme;
		std::optional<literal> m_literal;
		std::uint32_t m_line;

	public:
		Token(const token_type type, std::string lexeme, std::optional<literal> the_literal, const std::uint32_t line);

		[[nodiscard]] const token_type& get_type() const
		{
			return m_type;
		}

		[[nodiscard]] const std::string& get_lexeme() const
		{
			return m_lexeme;
		}

		[[nodiscard]] const std::optional<literal>& get_literal() const
		{
			return m_literal;
		}

		[[nodiscard]] std::uint32_t get_line() const
		{
			return m_line;
		}

		std::ostream& operator<<(std::ostream& out, const Token& token) const;
	};
}
