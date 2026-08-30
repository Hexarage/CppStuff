#pragma once

#include <algorithm>
#include <concepts>
#include <ranges>
#include <string>

template<typename T>
concept StringBuilder = requires(T t)
{
	{t()} -> std::same_as<std::string>;
};

template<auto value>
consteval auto& toStatic()
{
	return value;
}

template<auto maxSize, StringBuilder auto stringBuilder> // alternatively 
// requires std::invocable<decltype(stringBuilder)> && std::same_as<std::invoke_result_t<decltype(stringBuilder)>, std::string>
consteval auto toStringView()
{
	constexpr auto intermediateData = [] {
		std::array<char, maxSize> maxSizeArray{};
		auto const endPosition = std::ranges::copy(stringBuilder(), std::ranges::begin(maxSizeArray));
		auto const correctSize = std::ranges::distance(std::ranges::cbegin(maxSizeArray), endPosition.out);
		return std::pair{maxSizeArray, correctSize};
	}();
	static constexpr auto correctSizeArray = [&intermediateData]{
		std::array<char, intermediateData.second> correctSizeArray{};
		std::ranges::copy_n(std::ranges::cbegin(intermediateData.first), intermediateData.second, std::ranges::begin(correctSizeArray));
		return correctSizeArray;
	}();

	return std::string_view{toStatic<correctSizeArray>()}; // `toStatic<>()` is to ensure clang doesn't complain about static constexpr in consteval
}
