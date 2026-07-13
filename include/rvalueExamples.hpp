#pragma once

#include <string>

#include <MoveRef.hpp>
#include <ForwardRef.hpp>

struct ExampleStruct
{
	template<typename Param>
	explicit ExampleStruct(basics::ForwardingRef<Param> param)
	: data{param}
	{}

	void f(auto &&);

	std::string data;
};

void exampleF()
{

	// const char (&) [13] is forwarded to ExampleStruct constructor
	ExampleStruct s1{basics::ForwardingRef{"Hello there!"}};

	// std::string && is forwarded to ExampleStruct constructor
	ExampleStruct s2{basics::ForwardingRef{std::string{"Hello there!"}}};

	// std::string & is forwarded (a copy is made)
	std::string data{"Hello there!"};
	ExampleStruct s3{basics::ForwardingRef{data}};

	// std::string && is forwarded (a move is made)
	ExampleStruct s4{basics::ForwardingRef{std::move(data)}};
}