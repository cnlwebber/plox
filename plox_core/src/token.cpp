#include "Token.hpp"
#include "Value.hpp"

#include <cstdint>
#include <optional>
#include <ostream>
#include <string>
#include <utility>

namespace plox
{
	Token::Token(const token_type type, std::string lexeme, std::optional<literal> the_literal, const std::uint32_t line) :
		m_type(type),
		m_lexeme(std::move(lexeme)),
		m_literal(std::move(the_literal)),
		m_line(line)
	{
	}

	static auto operator<<(std::ostream& out, const Token& token) -> std::ostream&
	{
		return out << to_string(token.get_type()) << " " << token.get_lexeme() << " " << token.get_literal().value_or("");
	}
}