#include "Scanner.hpp"

namespace plox
{
	void Scanner::scan_token()
	{
		switch (char c = advance())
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
		default: ;
		}
	}

	// adds tokens (literal is either std::variant literal or std::nullopt)
	void Scanner::add_token(const token_type type, const std::optional<literal>& the_literal)
	{
		const std::string text = m_source.substr(m_start, m_current);
		m_tokens.push_back(Token(type, text, the_literal, m_line));
	}

	void Scanner::scan_tokens()
	{
		while (!at_end())
		{
			m_start = m_current;
			scan_token();
		}
		// changed literal parameter for Token to pass by value so that it can accept the r-value "std::nullopt" and move it (will always store value)
		m_tokens.push_back(Token(token_type::END_OF_FILE, "", std::nullopt, m_line));
	}
}
