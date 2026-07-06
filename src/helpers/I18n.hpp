#pragma once

#include <format>
#include <string>

/// Like t() in the Ruby version: In English mode, it looks the source string up in assets/en.yml,
/// and returns the translation if it exists. Otherwise, the original value is returned.
std::string t(std::string str);

/// In-place version of t().
void translate(std::string& str);

/// Translates the given std::format string with t(), then formats the arguments into it, so that
/// translations can move words around the placeholders. For example, t("{} und {} retten", goal,
/// "Tanja") turns into "<goal> & need to rescue Tanja" in English.
template<typename... Args>
    requires(sizeof...(Args) > 0)
std::string t(std::string format, const Args&... args)
{
    return std::vformat(t(std::move(format)), std::make_format_args(args...));
}
