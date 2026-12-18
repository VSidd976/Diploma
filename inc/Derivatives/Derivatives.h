#pragma once
#include <array>
#include "Functions.h"

constexpr double NaN = std::numeric_limits<double>::quiet_NaN();

struct InvalidExpr
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>&) { return NaN; }

    template<int Wrt>
    using Derivative = InvalidExpr;
};

template<typename T>
concept IsInvalid = std::derived_from<T, InvalidExpr>;

template<typename T>
concept IsValid = !IsInvalid<T>;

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

using Zero = Const<0.0>;
using One = Const<1.0>;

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
    using Derivative = Product<Frac<One, Expr>, typename Expr::template Derivative<Wrt>>;
};

template<IsValid R>
struct Sum<Zero, R>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return R::eval(x); }

    template<int Wrt>
    using Derivative = typename R::template Derivative<Wrt>;
};

template<IsValid L>
struct Sum<L, Zero>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x); }

    template<int Wrt>
    using Derivative = typename L::template Derivative<Wrt>;
};

template<>
struct Sum<Zero, Zero>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Zero;
};

template<IsValid R>
struct Sub<Zero, R>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return -R::eval(x); }

    template<int Wrt>
    using Derivative = Product<Const<-1.0>, typename R::template Derivative<Wrt>>;
};

template<IsValid L>
struct Sub<L, Zero>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x); }

    template<int Wrt>
    using Derivative = typename L::template Derivative<Wrt>;
};

template<>
struct Sub<Zero, Zero>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Zero;
};

template<IsValid R>
struct Product<Zero, R>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Zero;
};

template<IsValid L>
struct Product<L, Zero>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Zero;
};

template<>
struct Product<Zero, Zero>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Zero;
};

template<IsValid R>
struct Frac<Zero, R>
{
    template <std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 0.0; }

    template<int Wrt>
    using Derivative = Zero;
};

template<typename L>
struct Frac<L, Zero>: InvalidExpr {};

template<>
struct Frac<Zero, Zero>: InvalidExpr {};

template<IsValid R>
struct Sum<One, R>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 1.0 + R::eval(x); }

    template<int Wrt>
    using Derivative = typename R::template Derivative<Wrt>;
};

template<IsValid L>
struct Sum<L, One>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x) + 1.0; }

    template<int Wrt>
    using Derivative = typename L::template Derivative<Wrt>;
};

template<>
struct Sum<One, One>: Const<2.0> {};

template<IsValid R>
struct Sub<One, R>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 1.0 - R::eval(x); }

    template<int Wrt>
    using Derivative = Product<Const<-1.0>, typename R::template Derivative<Wrt>>;
};

template<IsValid L>
struct Sub<L, One>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x) - 1.0; }

    template<int Wrt>
    using Derivative = typename L::template Derivative<Wrt>;
};

template<>
struct Sub<One, One>: Zero {};

template<IsValid R>
struct Product<One, R>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return R::eval(x); }

    template<int Wrt>
    using Derivative = typename R::template Derivative<Wrt>;
};

template<IsValid L>
struct Product<L, One>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x); }

    template<int Wrt>
    using Derivative = typename L::template Derivative<Wrt>;
};

template<>
struct Product<One, One>: One {};

template<IsValid R>
struct Frac<One, R>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return 1.0 / R::eval(x); }

    template<int Wrt>
    using Derivative = Frac<Product<Const<-1.0>, typename R::template Derivative<Wrt>>, Product<R, R>>;
};

template<IsValid L>
struct Frac<L, One>
{
    template<std::size_t N>
    static constexpr double eval(const std::array<double, N>& x) { return L::eval(x); }

    template<int Wrt>
    using Derivative = typename L::template Derivative<Wrt>;
};

template<>
struct Frac<One, One>: One {};

template<>
struct Sum<One, Zero>: One {};

template<>
struct Sum<Zero, One>: One {};

template<>
struct Sub<One, Zero>: One {};

template<>
struct Sub<Zero, One>: Const<-1.0> {};

template<>
struct Product<One, Zero>: Zero {};

template<>
struct Product<Zero, One>: Zero {};

template<>
struct Frac<Zero, One>: Zero {};

template<>
struct Frac<One, Zero>: InvalidExpr {};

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
