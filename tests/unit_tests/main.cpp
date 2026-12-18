#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <array>
#include <cmath>
#include <type_traits>

#include "Derivatives.h"

using Catch::Matchers::WithinRel;
using Catch::Matchers::WithinAbs;

template <typename Expr, int Wrt, std::size_t N>
double numerical_derivative(std::array<double, N> x, double h = 1e-6) {
    auto x_plus = x;
    auto x_minus = x;
    x_plus[Wrt] += h;
    x_minus[Wrt] -= h;
    return (Expr::eval(x_plus) - Expr::eval(x_minus)) / (2.0 * h);
}

using X = Var<0>;
using Y = Var<1>;
using Bad = Frac<One, Zero>;

TEST_CASE("Compile-time evaluation and simplifications", "[constexpr]")
{
    constexpr std::array<double, 2> pt{3.0, 4.0};

    STATIC_REQUIRE(Const<5.0>::eval(pt) == 5.0);
    STATIC_REQUIRE(Zero::eval(pt) == 0.0);
    STATIC_REQUIRE(One::eval(pt) == 1.0);
    STATIC_REQUIRE(X::eval(pt) == 3.0);
    STATIC_REQUIRE(Y::eval(pt) == 4.0);

    STATIC_REQUIRE(std::is_same_v<Const<5.0>::Derivative<0>, Zero>);
    STATIC_REQUIRE(std::is_same_v<X::Derivative<0>, One>);
    STATIC_REQUIRE(std::is_same_v<X::Derivative<1>, Zero>);

    STATIC_REQUIRE(std::is_same_v<Sum<Zero, X>::Derivative<0>, One>);
    STATIC_REQUIRE(std::is_same_v<Sum<X, Zero>::Derivative<0>, One>);
    STATIC_REQUIRE(std::is_same_v<Sum<Zero, Zero>::Derivative<0>, Zero>);
    STATIC_REQUIRE(std::is_same_v<Product<Zero, X>::Derivative<0>, Zero>);
    STATIC_REQUIRE(std::is_same_v<Product<X, Zero>::Derivative<0>, Zero>);
    STATIC_REQUIRE(std::is_same_v<Frac<Zero, X>::Derivative<0>, Zero>);

    STATIC_REQUIRE(Sum<One, One>::eval(pt) == 2.0);
    STATIC_REQUIRE(Sub<One, One>::eval(pt) == 0.0);
    STATIC_REQUIRE(Product<One, X>::eval(pt) == 3.0);
    STATIC_REQUIRE(std::is_same_v<Product<One, X>::Derivative<0>, One>);
    STATIC_REQUIRE(std::is_same_v<Frac<X, One>::Derivative<0>, One>);
}

TEST_CASE("InvalidExpr compile-time propagation", "[invalid]")
{
    STATIC_REQUIRE(IsInvalid<Frac<X, Zero>>);
    STATIC_REQUIRE(IsInvalid<Frac<Zero, Zero>>);
    STATIC_REQUIRE(IsInvalid<Ln<Const<0.0>>>);
    STATIC_REQUIRE(IsInvalid<Ln<Const<-5.0>>>);
    STATIC_REQUIRE(IsInvalid<Ln<Const<NaN>>>);
    STATIC_REQUIRE(IsInvalid<InvalidExpr::Derivative<0>>);

    STATIC_REQUIRE(IsInvalid<Sum<X, Bad>>);
    STATIC_REQUIRE(IsInvalid<Sum<Bad, X>>);
    STATIC_REQUIRE(IsInvalid<Sub<X, Bad>>);
    STATIC_REQUIRE(IsInvalid<Product<X, Bad>>);
    STATIC_REQUIRE(IsInvalid<Frac<X, Bad>>);
    STATIC_REQUIRE(IsInvalid<Sin<Bad>>);
    STATIC_REQUIRE(IsInvalid<Cos<Bad>>);
    STATIC_REQUIRE(IsInvalid<Exp<Bad>>);
    STATIC_REQUIRE(IsInvalid<Ln<Bad>>);

    STATIC_REQUIRE(IsInvalid<Sum<Zero, Bad>>);
    STATIC_REQUIRE(IsInvalid<Product<Zero, Bad>>);
    STATIC_REQUIRE(IsInvalid<Frac<Zero, Bad>>);
}

TEST_CASE("Basic differentiation rules", "[derivative]")
{
    std::array<double, 2> pt{2.0, 3.0};

    SECTION("Sum and Sub")
    {
        using F = Sum<X, Y>;
        REQUIRE_THAT(F::Derivative<0>::eval(pt), WithinAbs(1.0, 1e-12));
        REQUIRE_THAT(F::Derivative<1>::eval(pt), WithinAbs(1.0, 1e-12));

        using G = Sub<Zero, X>;
        REQUIRE_THAT(G::Derivative<0>::eval(pt), WithinAbs(-1.0, 1e-12));
    }

    SECTION("Product rule: x^2")
    {
        using F = Product<X, X>;
        REQUIRE_THAT(F::Derivative<0>::eval(pt), WithinRel(4.0, 1e-12));
        REQUIRE_THAT(F::Derivative<1>::eval(pt), WithinAbs(0.0, 1e-12));
    }

    SECTION("Quotient rule: x / y")
    {
        using F = Frac<X, Y>;
        REQUIRE_THAT(F::Derivative<0>::eval(pt), WithinRel(1.0 / 3.0, 1e-12));
        REQUIRE_THAT(F::Derivative<1>::eval(pt), WithinRel(-2.0 / 9.0, 1e-12));
    }

    SECTION("Elementary functions")
    {
        std::array<double, 1> p{1.2};

        REQUIRE_THAT(Sin<X>::Derivative<0>::eval(p), WithinRel(std::cos(1.2), 1e-9));
        REQUIRE_THAT(Cos<X>::Derivative<0>::eval(p), WithinRel(-std::sin(1.2), 1e-9));
        REQUIRE_THAT(Exp<X>::Derivative<0>::eval(p), WithinRel(std::exp(1.2), 1e-9));
        REQUIRE_THAT(Ln<X>::Derivative<0>::eval(p), WithinRel(1.0 / 1.2, 1e-9));
    }
}

TEST_CASE("Chain rule and higher-order derivatives", "[chain]")
{
    std::array<double, 2> pt{0.7, 1.5};

    SECTION("Complex composition: (sin(x*y) + exp(x)) / (ln(y) - 1)")
    {
        using Num = Sum<Sin<Product<X, Y>>, Exp<X>>;
        using Den = Sub<Ln<Y>, One>;
        using F = Frac<Num, Den>;

        REQUIRE_THAT(F::Derivative<0>::eval(pt),
                     WithinRel(numerical_derivative<F, 0>(pt), 1e-5));
        REQUIRE_THAT(F::Derivative<1>::eval(pt),
                     WithinRel(numerical_derivative<F, 1>(pt), 1e-5));
    }

    SECTION("Second derivative of sin(x) is -sin(x)")
    {
        std::array<double, 1> p{0.8};
        using D2 = Sin<X>::Derivative<0>::Derivative<0>;
        REQUIRE_THAT(D2::eval(p), WithinRel(-std::sin(0.8), 1e-9));
    }

    SECTION("Derivative with respect to unused variable")
    {
        using F = Sum<Sin<X>, Exp<Y>>;
        REQUIRE_THAT(F::Derivative<99>::eval(pt), WithinAbs(0.0, 1e-12));
    }
}

TEST_CASE("Runtime edge cases", "[edge]")
{
    std::array<double, 2> pt{1.0, 0.0};

    REQUIRE(std::isnan(Bad::eval(pt)));
    REQUIRE(std::isinf(Frac<X, Y>::eval(pt)));
    REQUIRE(std::isnan(Ln<X>::eval(std::array<double, 1>{-2.0})));
    REQUIRE(std::isinf(Ln<X>::eval(std::array<double, 1>{0.0})));
}
