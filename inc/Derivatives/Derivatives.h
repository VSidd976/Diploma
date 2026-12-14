#pragma once
#include <array>
#include "Functions.h"

constexpr double NaN = std::numeric_limits<double>::quiet_NaN();

struct InvalidExpr
{
    template<std::size_t N>
    constexpr double eval(const std::array<double, N>&) { return NaN; }

    template<int Wrt>
    using Derivative = InvalidExpr;
};

template<typename T>
concept IsInvalid = std::derived_from<T, InvalidExpr>;

template<double V>
concept NonPositive = (V <= 0) || (V != V);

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
    using Derivative = Product<Frac<Const<1.0>, Expr>, typename Expr::template Derivative<Wrt>>;
};

template<typename R>
struct Sum<Const<0.0>, R>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return R::eval(x); }

    template<int Wrt>
    using Derivative = typename R::template Derivative<Wrt>;
};

template<typename L>
struct Sum<L, Const<0.0>>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x); }

    template<int Wrt>
    using Derivative = typename L::template Derivative<Wrt>;
};

template<>
struct Sum<Const<0.0>, Const<0.0>>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Const<0.0>;
};

template<typename R>
struct Sub<Const<0.0>, R>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return -R::eval(x); }

    template<int Wrt>
    using Derivative = Product<Const<-1.0>, typename R::template Derivative<Wrt>>;
};

template<typename L>
struct Sub<L, Const<0.0>>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x); }

    template<int Wrt>
    using Derivative = typename L::template Derivative<Wrt>;
};

template<>
struct Sub<Const<0.0>, Const<0.0>>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Const<0.0>;
};

template<typename R>
struct Product<Const<0.0>, R>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Const<0.0>;
};

template<typename L>
struct Product<L, Const<0.0>>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Const<0.0>;
};

template<>
struct Product<Const<0.0>, Const<0.0>>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Const<0.0>;
};

template<typename R>
struct Frac<Const<0.0>, R>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Const<0.0>;
};

template<typename L>
struct Frac<L, Const<0.0>>: InvalidExpr {};

template<>
struct Frac<Const<0.0>, Const<0.0>>: InvalidExpr {};

template<double V>
requires NonPositive<V>
struct Ln<Const<V>>: InvalidExpr {};

template<typename L, IsInvalid R>
struct Sum<L, R>: InvalidExpr {};

template<IsInvalid L, typename R>
struct Sum<L, R>: InvalidExpr {};

template<IsInvalid L, IsInvalid R>
struct Sum<L, R>: InvalidExpr {};

template<typename L, IsInvalid R>
struct Sub<L, R>: InvalidExpr {};

template<IsInvalid L, typename R>
struct Sub<L, R>: InvalidExpr {};

template<IsInvalid L, IsInvalid R>
struct Sub<L, R>: InvalidExpr {};

template<typename L, IsInvalid R>
struct Product<L, R>: InvalidExpr {};

template<IsInvalid L, typename R>
struct Product<L, R>: InvalidExpr {};

template<IsInvalid L, IsInvalid R>
struct Product<L, R>: InvalidExpr {};

template<typename L, IsInvalid R>
struct Frac<L, R>: InvalidExpr {};

template<IsInvalid L, typename R>
struct Frac<L, R>: InvalidExpr {};

template<IsInvalid L, IsInvalid R>
struct Frac<L, R>: InvalidExpr {};

template<IsInvalid Expr>
struct Sin<Expr>: InvalidExpr {};

template<IsInvalid Expr>
struct Cos<Expr>: InvalidExpr {};

template<IsInvalid Expr>
struct Exp<Expr>: InvalidExpr {};

template<IsInvalid Expr>
struct Ln<Expr>: InvalidExpr {};
