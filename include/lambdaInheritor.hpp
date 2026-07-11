#pragma once

#include <utility>
#include <type_traits>

template<typename ... Base>
class LambdaCombiner : Base...
{
public:
	template<typename ... T>
	LambdaCombiner(T&& ... t) : Base(std::forward<T>(t))...
	{}

	using Base::operator()...;
private:
};

template<typename ... T>
LambdaCombiner(T...) -> LambdaCombiner<std::decay_t<T>...>;


#include <iostream>
#include <string>

void LambdaCombinerExampleUse()
{
	auto test = LambdaCombiner(
		[]() -> int
		{
			std::cout << "Empty Lambda\n";
			return 0;
		},
		[](int arg)
		{
			std::cout << "Int Lambda: " << arg << "\n";
		},
    	[](double arg)
    	{
    	    std::cout << "Double Lambda: " << arg << "\n";
    	},
    	[](std::string arg)
    	{
    	    std::cout << "String Lambda: " << arg << "\n";
    	}
	);

	test("Hello there!");
}