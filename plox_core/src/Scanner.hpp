// ReSharper disable CppClangTidyClangDiagnosticPadded
#pragma once

#include <map>
#include <optional>

#include "Token.hpp"

#include <vector>


namespace plox
{
	class Scanner
	{
		static std::map<std::string, token_type> m_keywords;

		std::string m_source;
		std::vector<Token> m_tokens;
		std::uint32_t m_start;
		std::uint32_t m_current;
		std::uint32_t m_line;

		auto scan_token() -> void;
		auto match(const char& c) -> bool;
		[[nodiscard]] auto peek() const -> char;
		[[nodiscard]] auto peek_ahead() const -> char;
		auto string() -> void;
		auto number() -> void;
		auto identifier() -> void;

		auto add_token(token_type type, const std::optional<literal>& the_literal) -> void;

		// adds non-literal token
		auto add_token(const token_type type) -> void
		{
			add_token(type, std::nullopt);
		}

		auto at_end() const -> bool
		{
			return m_current >= m_source.length();
		}

		auto advance() -> char&
		{
			return m_source.at(m_current++);
		}

	public:
		// explicit blocks implicit conversion of std::string <-> plox::Scanner (implicit conversion is allowed for single argument constructors)
		explicit Scanner(std::string source);
		auto scan_tokens() -> void;
	};
}
