// The code and information here was obtained/inspired by a video by lefticus (Jason Turner) on move semantics

#pragma once

#include <moveCtor.hpp> // some concepts to detect if a class has a move constructor
#include <lifetimeBound.hpp> // macro defs to use clang::lifetimebound if available

namespace basics
{
	template<typename T>
	concept movable = std::is_move_constructible_v<T> && std::is_move_assignable_v<T> && not std::is_const_v<T>
						&& not std::is_pointer_v<T> && not std::is_reference_v<T>;
	
	template<typename T>
	requires movable<T> && hasMoveCtor<T>
	struct [[nodiscard]] MoveRef
	{
		using valueType = T;
		using pointerType = std::add_pointer_t<T>;
		using referenceType = std::add_rvalue_reference_t<T>;

		MoveRef(MoveRef &&) = delete("Shouldn't move a ref (auto obj = std::move(ref)) instead use (Type obj = ref)");
		MoveRef(const MoveRef &) = delete("Shouldn't copy a ref (auto obj = ref) instead (Type obj = ref)");
		MoveRef& operator=(MoveRef &&) = delete("Shouldn't move assign a ref (ref = std::move(ref))");
		MoveRef& operator=(const MoveRef &) = delete("Shouldn't copy assign a ref (ref = other_ref)");

		[[nodiscard]] explicit constexpr MoveRef(referenceType reference LIFETIMEBOUND) noexcept : ref{&reference} {}

		MoveRef(const T&) = delete("This type should only be used with rvalue reference types");

		[[nodiscard]] constexpr operator referenceType() noexcept LIFETIMEBOUND {return static_cast<referenceType>(*ref);}
		[[nodiscard]] constexpr referenceType take() noexcept LIFETIMEBOUND {return static_cast<referenceType>(*ref);}

	private:
		pointerType ref;
	};
}

