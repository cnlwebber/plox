#ifndef #SCANNER_HPP
#define #SCANNER_HPP

#include <optional>

#include "Token.hpp"

#include <vector>

namespace plox
{
	class Scanner
	{
		std::string m_source;
		std::vector<Token> m_tokens;
		std::uint32_t m_start;
		std::uint32_t m_current;
		std::uint32_t m_line;
		void scan_token();

		void add_token(token_type type, const std::optional<literal>& the_literal);

		// adds non-literal token
		inline void add_token(const token_type type)
		{
			add_token(type, std::nullopt);
		}

		inline bool at_end() const
		{
			return m_current >= m_source.length();
		}

		inline char& advance()
		{
			return m_source.at(m_current++);
		}

	public:
		Vector(std::string source);
		void scan_tokens();
	};
}


#endif // SCANNER_HPP