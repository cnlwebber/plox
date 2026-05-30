// ReSharper disable CppClangTidyClangDiagnosticPadded
#pragma once

#include "Value.hpp"

#include <cstdint>
#include <optional>
#include <string>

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

	inline auto to_string(const token_type e) -> const char*
	{
		switch (e)
		{
		case token_type::LEFT_PAREN: return "left_paren";
		case token_type::RIGHT_PAREN: return "right_paren";
		case token_type::LEFT_BRACE: return "left_brace";
		case token_type::RIGHT_BRACE: return "right_brace";
		case token_type::COMMA: return "comma";
		case token_type::DOT: return "dot";
		case token_type::MINUS: return "minus";
		case token_type::PLUS: return "plus";
		case token_type::SEMICOLON: return "semicolon";
		case token_type::SLASH: return "slash";
		case token_type::STAR: return "star";
		case token_type::BANG: return "bang";
		case token_type::BANG_EQUAL: return "bang_equal";
		case token_type::EQUAL: return "equal";
		case token_type::EQUAL_EQUAL: return "equal_equal";
		case token_type::GREATER: return "greater";
		case token_type::GREATER_EQUAL: return "greater_equal";
		case token_type::LESS: return "less";
		case token_type::LESS_EQUAL: return "less_equal";
		case token_type::IDENTIFIER: return "identifier";
		case token_type::STRING: return "string";
		case token_type::NUMBER: return "number";
		case token_type::AND: return "and";
		case token_type::CLASS: return "class";
		case token_type::ELSE: return "else";
		case token_type::FALSE: return "false";
		case token_type::FUN: return "fun";
		case token_type::FOR: return "for";
		case token_type::IF: return "if";
		case token_type::NIL: return "nil";
		case token_type::OR: return "or";
		case token_type::PRINT: return "print";
		case token_type::RETURN: return "return";
		case token_type::SUPER: return "super";
		case token_type::THIS: return "this";
		case token_type::TRUE: return "true";
		case token_type::VAR: return "var";
		case token_type::WHILE: return "while";
		case token_type::END_OF_FILE: return "end_of_file";
		}
		return "";
	}


	class Token
	{
		token_type m_type;
		std::string m_lexeme;
		std::optional<literal> m_literal;
		std::uint32_t m_line;

	public:
		Token(token_type type, std::string lexeme, std::optional<literal> the_literal, std::uint32_t line);

		[[nodiscard]] auto get_type() const -> const token_type&
		{
			return m_type;
		}

		[[nodiscard]] auto get_lexeme() const -> const std::string&
		{
			return m_lexeme;
		}

		[[nodiscard]] auto get_literal() const -> const std::optional<literal>&
		{
			return m_literal;
		}

		[[nodiscard]] auto get_line() const -> std::uint32_t
		{
			return m_line;
		}
	};
}
