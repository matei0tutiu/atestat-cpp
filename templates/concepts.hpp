#pragma once
#include <iostream>
#include <type_traits>

template <typename T>
concept Trivial = std::is_trivially_copyable_v<T> &&
                  std::is_trivially_destructible_v<T>;

template <typename T>
concept Streamable = requires(std::ostream &os, const T &t) {
    { os << t } -> std::same_as<std::ostream &>;
};

template <typename T>
concept GameValueType = Trivial<T> && Streamable<T>;

template <typename T>
concept Updatable = requires(T &t, float deltaTime) {
    { t.Update(deltaTime) } -> std::same_as<void>;
};