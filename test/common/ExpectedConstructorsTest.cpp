// SPDX-License-Identifier: CC0-1.0
#include <experimental/expected.hpp>
#include <gtest/gtest.h>
#include <initializer_list>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

struct takes_init_and_variadic {
  std::vector<int> v;
  std::tuple<int, int> t;
  template <class... Args>
  takes_init_and_variadic(std::initializer_list<int> l, Args &&...args)
      : v(l), t(std::forward<Args>(args)...) {}
};

TEST(ExpectedConstructorsTest, Constructors) {
  {
    cxx20::expected<int, int> e;
    EXPECT_TRUE(e);
    EXPECT_EQ(e, 0);
  }

  {
    cxx20::expected<int, int> e = cxx20::unexpected(0);
    EXPECT_FALSE(e);
    EXPECT_EQ(e.error(), 0);
  }

  {
    cxx20::expected<int, int> e(cxx20::unexpect, 0);
    EXPECT_FALSE(e);
    EXPECT_EQ(e.error(), 0);
  }

  {
    cxx20::expected<int, int> e(std::in_place, 42);
    EXPECT_TRUE(e);
    EXPECT_EQ(e, 42);
  }

  {
    cxx20::expected<std::vector<int>, int> e(std::in_place, {0, 1});
    EXPECT_TRUE(e);
    EXPECT_EQ((*e)[0], 0);
    EXPECT_EQ((*e)[1], 1);
  }

  {
    cxx20::expected<std::tuple<int, int>, int> e(std::in_place, 0, 1);
    EXPECT_TRUE(e);
    EXPECT_EQ(std::get<0>(*e), 0);
    EXPECT_EQ(std::get<1>(*e), 1);
  }

  {
    cxx20::expected<takes_init_and_variadic, int> e(std::in_place, {0, 1}, 2,
                                                    3);
    EXPECT_TRUE(e);
    EXPECT_EQ(e->v[0], 0);
    EXPECT_EQ(e->v[1], 1);
    EXPECT_EQ(std::get<0>(e->t), 2);
    EXPECT_EQ(std::get<1>(e->t), 3);
  }

  {
    cxx20::expected<int, int> e;
    EXPECT_TRUE(std::is_default_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_copy_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_move_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_copy_assignable_v<decltype(e)>);
    EXPECT_TRUE(std::is_move_assignable_v<decltype(e)>);
    EXPECT_TRUE(std::is_trivially_copy_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_trivially_copy_assignable_v<decltype(e)>);
    EXPECT_TRUE(std::is_trivially_move_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_trivially_move_assignable_v<decltype(e)>);
  }

  {
    cxx20::expected<int, std::string> e;
    EXPECT_TRUE(std::is_default_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_copy_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_move_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_copy_assignable_v<decltype(e)>);
    EXPECT_TRUE(std::is_move_assignable_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_copy_constructible_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_copy_assignable_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_move_constructible_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_move_assignable_v<decltype(e)>);
  }

  {
    cxx20::expected<std::string, int> e;
    EXPECT_TRUE(std::is_default_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_copy_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_move_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_copy_assignable_v<decltype(e)>);
    EXPECT_TRUE(std::is_move_assignable_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_copy_constructible_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_copy_assignable_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_move_constructible_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_move_assignable_v<decltype(e)>);
  }

  {
    cxx20::expected<std::string, std::string> e;
    EXPECT_TRUE(std::is_default_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_copy_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_move_constructible_v<decltype(e)>);
    EXPECT_TRUE(std::is_copy_assignable_v<decltype(e)>);
    EXPECT_TRUE(std::is_move_assignable_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_copy_constructible_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_copy_assignable_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_move_constructible_v<decltype(e)>);
    EXPECT_FALSE(std::is_trivially_move_assignable_v<decltype(e)>);
  }

  {
    cxx20::expected<void, int> e;
    EXPECT_TRUE(e);
  }

  {
    cxx20::expected<void, int> e(cxx20::unexpect, 42);
    EXPECT_FALSE(e);
    EXPECT_EQ(e.error(), 42);
  }
}

namespace {

struct TrivialInitErr {
  int Sum = 0;
  int Tag = 0;
  constexpr TrivialInitErr(std::initializer_list<int> List, int TagVal)
      : Tag(TagVal) {
    for (int V : List) {
      Sum += V;
    }
  }
};

struct ExplicitSource {
  int Value = 0;
};

struct ExplicitTarget {
  int Value = 0;
  bool FromMove = false;
  explicit ExplicitTarget(const ExplicitSource &Src) : Value(Src.Value) {}
  explicit ExplicitTarget(ExplicitSource &&Src)
      : Value(Src.Value), FromMove(true) {}
};

} // namespace

TEST(ExpectedConstructorsTest, VoidConstructors) {
  // Test expected<void, E> unexpect and converting constructors.
  //
  //   1.  Multi-arg unexpect construction for trivial and non-trivial E.
  //   2.  Initializer-list unexpect construction for trivial and non-trivial E.
  //   3.  Implicit converting copy and move constructors for void.
  //   4.  Explicit converting copy and move constructors for void.

  // Multi-arg unexpect construction for trivial and non-trivial E.
  {
    static_assert(std::is_trivially_destructible_v<std::pair<int, int>>);
    cxx20::expected<void, std::pair<int, int>> TrivialErr(cxx20::unexpect, 1,
                                                          2);
    EXPECT_FALSE(TrivialErr);
    EXPECT_EQ(TrivialErr.error().first, 1);
    EXPECT_EQ(TrivialErr.error().second, 2);

    static_assert(!std::is_trivially_destructible_v<std::string>);
    cxx20::expected<void, std::string> NonTrivialErr(cxx20::unexpect,
                                                     std::size_t{3}, 'a');
    EXPECT_FALSE(NonTrivialErr);
    EXPECT_EQ(NonTrivialErr.error(), "aaa");
  }

  // Initializer-list unexpect construction for trivial and non-trivial E.
  {
    static_assert(std::is_trivially_destructible_v<TrivialInitErr>);
    cxx20::expected<void, TrivialInitErr> TrivialErr(cxx20::unexpect, {1, 2, 3},
                                                     4);
    EXPECT_FALSE(TrivialErr);
    EXPECT_EQ(TrivialErr.error().Sum, 6);
    EXPECT_EQ(TrivialErr.error().Tag, 4);

    static_assert(!std::is_trivially_destructible_v<takes_init_and_variadic>);
    cxx20::expected<void, takes_init_and_variadic> NonTrivialErr(
        cxx20::unexpect, {0, 1}, 2, 3);
    EXPECT_FALSE(NonTrivialErr);
    EXPECT_EQ(NonTrivialErr.error().v[0], 0);
    EXPECT_EQ(NonTrivialErr.error().v[1], 1);
    EXPECT_EQ(std::get<0>(NonTrivialErr.error().t), 2);
    EXPECT_EQ(std::get<1>(NonTrivialErr.error().t), 3);
  }

  // Implicit converting copy and move constructors for void.
  {
    static_assert(std::is_convertible_v<const cxx20::expected<void, int> &,
                                        cxx20::expected<void, long>>);
    static_assert(std::is_convertible_v<cxx20::expected<void, int> &&,
                                        cxx20::expected<void, long>>);

    cxx20::expected<void, int> ValSrc;
    cxx20::expected<void, long> ValCopy = ValSrc;
    cxx20::expected<void, long> ValMove = std::move(ValSrc);
    EXPECT_TRUE(ValCopy.has_value());
    EXPECT_TRUE(ValMove.has_value());

    cxx20::expected<void, int> ErrSrc(cxx20::unexpect, 42);
    cxx20::expected<void, long> ErrCopy = ErrSrc;
    cxx20::expected<void, long> ErrMove = std::move(ErrSrc);
    EXPECT_FALSE(ErrCopy.has_value());
    EXPECT_FALSE(ErrMove.has_value());
    EXPECT_EQ(ErrCopy.error(), 42L);
    EXPECT_EQ(ErrMove.error(), 42L);

    cxx20::expected<void, const char *> StrValSrc;
    cxx20::expected<void, std::string> StrValCopy = StrValSrc;
    cxx20::expected<void, std::string> StrValMove = std::move(StrValSrc);
    EXPECT_TRUE(StrValCopy.has_value());
    EXPECT_TRUE(StrValMove.has_value());

    cxx20::expected<void, const char *> StrErrSrc(cxx20::unexpect, "fail");
    cxx20::expected<void, std::string> StrErrCopy = StrErrSrc;
    cxx20::expected<void, std::string> StrErrMove = std::move(StrErrSrc);
    EXPECT_FALSE(StrErrCopy.has_value());
    EXPECT_FALSE(StrErrMove.has_value());
    EXPECT_EQ(StrErrCopy.error(), "fail");
    EXPECT_EQ(StrErrMove.error(), "fail");
  }

  // Explicit converting copy and move constructors for void.
  {
    static_assert(
        !std::is_convertible_v<const cxx20::expected<void, ExplicitSource> &,
                               cxx20::expected<void, ExplicitTarget>>);
    static_assert(
        !std::is_convertible_v<cxx20::expected<void, ExplicitSource> &&,
                               cxx20::expected<void, ExplicitTarget>>);

    cxx20::expected<void, ExplicitSource> ValSrc;
    cxx20::expected<void, ExplicitTarget> ValCopy(ValSrc);
    cxx20::expected<void, ExplicitTarget> ValMove(std::move(ValSrc));
    EXPECT_TRUE(ValCopy.has_value());
    EXPECT_TRUE(ValMove.has_value());

    cxx20::expected<void, ExplicitSource> ErrSrc(cxx20::unexpect,
                                                 ExplicitSource{7});
    cxx20::expected<void, ExplicitTarget> ErrCopy(ErrSrc);
    cxx20::expected<void, ExplicitTarget> ErrMove(std::move(ErrSrc));
    EXPECT_FALSE(ErrCopy.has_value());
    EXPECT_FALSE(ErrMove.has_value());
    EXPECT_EQ(ErrCopy.error().Value, 7);
    EXPECT_FALSE(ErrCopy.error().FromMove);
    EXPECT_EQ(ErrMove.error().Value, 7);
    EXPECT_TRUE(ErrMove.error().FromMove);

    static_assert(
        !std::is_convertible_v<const cxx20::expected<void, std::string_view> &,
                               cxx20::expected<void, std::string>>);
    static_assert(
        !std::is_convertible_v<cxx20::expected<void, std::string_view> &&,
                               cxx20::expected<void, std::string>>);

    cxx20::expected<void, std::string_view> SvValSrc;
    cxx20::expected<void, std::string> SvValCopy(SvValSrc);
    cxx20::expected<void, std::string> SvValMove(std::move(SvValSrc));
    EXPECT_TRUE(SvValCopy.has_value());
    EXPECT_TRUE(SvValMove.has_value());

    cxx20::expected<void, std::string_view> SvErrSrc(cxx20::unexpect, "err");
    cxx20::expected<void, std::string> SvErrCopy(SvErrSrc);
    cxx20::expected<void, std::string> SvErrMove(std::move(SvErrSrc));
    EXPECT_FALSE(SvErrCopy.has_value());
    EXPECT_FALSE(SvErrMove.has_value());
    EXPECT_EQ(SvErrCopy.error(), "err");
    EXPECT_EQ(SvErrMove.error(), "err");
  }
}
