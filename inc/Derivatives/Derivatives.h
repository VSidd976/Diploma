#pragma once
#include <array>
#include "Functions.h"

template <double V>
struct Const
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>&) { return V; }

    template <int Wrt>
    using Derivative = Const<0.0>;
};

template <int ID>
struct Var
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return x[ID]; }

    template <int Wrt>
    using Derivative = Const<(Wrt == ID ? 1.0 : 0.0)>;
};

template <typename L, typename R>
struct Sum
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x) + R::eval(x); }

    template <int Wrt>
    using Derivative = Sum<typename L::template Derivative<Wrt>,
    typename R::template Derivative<Wrt>>;
};

template<typename L, typename R>
struct Sub
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x) - R::eval(x); }

    template<int Wrt>
    using Derivative = Sub<typename L::template Derivative<Wrt>,
    typename R::template Derivative<Wrt>>;
};

template <typename L, typename R>
struct Product
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x) * R::eval(x); }

    template <int Wrt>
    using Derivative = Sum<Product<typename L::template Derivative<Wrt>, R>,
    Product<L, typename R::template Derivative<Wrt>>>;
};

template<typename L, typename R>
struct Frac
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x) / R::eval(x); }

    template<int Wrt>
    using Derivative = Frac<Sub<Product<typename L::template Derivative<Wrt>, R>,
    Product<L, typename R::template Derivative<Wrt>>>, Product<R, R>>;
};

template<typename Expr>
struct Cos;

template<typename Expr>
struct Sin
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return ct_math::sin(Expr::eval(x)); }

    template<int Wrt>
    using Derivative = Product<Cos<Expr>, typename Expr::template Derivative<Wrt>>;
};

template<typename Expr>
struct Cos
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return ct_math::cos(Expr::eval(x)); }

    template<int Wrt>
    using Derivative = Product<Product<Const<-1.0>, Sin<Expr>>, typename Expr::template Derivative<Wrt>>;
};

template<typename Expr>
struct Exp
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return ct_math::exp(Expr::eval(x)); }

    template<int Wrt>
    using Derivative = Product<Exp<Expr>, typename Expr::template Derivative<Wrt>>;
};

template<typename Expr>
struct Ln
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return ct_math::log(Expr::eval(x)); }

    template<int Wrt>
    using Derivative = Product<Frac<Const<1.0>, Var<Wrt>>, typename Expr::template Derivative<Wrt>>;
};
