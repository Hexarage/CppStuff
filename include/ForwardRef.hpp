// The code and information here was obtained/inspired by a video by lefticus (Jason Turner) on move semantics

#pragma once

#include <type_traits>

#include <lifetimeBound.hpp> // macro defs to use clang::lifetimebound if available

namespace basics
{
	template<typename T> struct [[nodiscard]] ForwardingRef
	{
		using pointerType = std::add_pointer_t<std::remove_reference_t<T>>;
		using referenceType = T;

		ForwardingRef(ForwardingRef &&) = delete("Shouldn't move a ref (auto obj = std::move(ref)) instead do (Type obj = ref)");
		ForwardingRef(const ForwardingRef &) = delete("Shouldn't copy a ref (auto obj = ref) instead do (Type obj = ref)");
		ForwardingRef& operator=(ForwardingRef &&) = delete("Shouldn't move assign a ref (ref = std::move(other_ref))");
		ForwardingRef& operator=(const ForwardingRef &) = delete("Shouldn't copy assign a ref (ref = other_ref)");

		[[nodiscard]] explicit constexpr ForwardingRef(referenceType reference LIFETIMEBOUND) noexcept : ref{&reference}{};
		[[nodiscard]] constexpr operator referenceType() noexcept LIFETIMEBOUND {return static_cast<referenceType>(*ref);}
		[[nodiscard]] constexpr referenceType take() noexcept LIFETIMEBOUND {return static_cast<referenceType>(*ref);}

	private:
		pointerType ref;
	};

	template<typename T> ForwardingRef(T&&) -> ForwardingRef<T&&>;
}

