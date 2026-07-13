#pragma once

#include <concepts>

namespace basics
{
	template<class P> struct DetectMoveConstructor
	{
		operator P const&();
		operator P &&;
	};

	template<typename T>
	concept copyableXorMoveable = requires(T t, DetectMoveConstructor<T> m)
	{
		// borrowed from
		// https://stackoverflow.com/questions/51901837/how-to-get-if-a-type-is-truly-move-constructible/51912859#51912859
		// if the line below compiles then we know that we only have either
		// a move assignment or a copy assignment
		// otherwise it'd be ambiguous
		// also can't detect the constructor due to MSVC appearing to have a bug, however assignment is valid
		t = m;
	};

	template<typename T>
	concept hasMoveCtor = std::move_constructible<T> && !copyableXorMoveable<T>;
}