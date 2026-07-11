#pragma once

template<int expirationYear>
constexpr bool isBeforeYear()
{
	const int currentYear = (__DATE__[7] - '0') * 1000 +
                            (__DATE__[8] - '0') * 100 +
                            (__DATE__[9] - '0') * 10 + (__DATE__[10] - '0');
	return currentYear < expirationYear;
}

auto exampleAdd(auto lhs, auto rhs) -> decltype(lhs + rhs)
	requires(isBeforeYear<2027>()) // causes code to not compile if the year is at or after 2027
{
	return lhs + rhs;
}