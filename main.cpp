#include <cassert>
#include <cstddef>
#include <stdexcept>

namespace mahlophe
{
  struct p_t
  {
    int x, y;
  };

  struct IDraw
  {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  bool operator==(p_t a, p_t b)
  {
    return a.x == b.x && a.y == b.y;
  }

  bool operator!=(p_t a, p_t b)
  {
    return !(a == b);
  }

  template< class T >
  T *extend(const T *a, size_t sz, size_t d)
  {
    T *r = new T[sz + d];
    for (size_t i = 0; i < sz; ++i)
    {
      try
      {
        r[i] = a[i];
      }
      catch (...)
      {
        delete[] r;
        throw;
      }
    }
    return r;
  }

  void points(const IDraw &shp, p_t **pts, size_t &sz)
  {
    p_t first = shp.begin();
    size_t cap_res = 1, sz_res = 0;
    p_t *res = new p_t[cap_res];
    try
    {
      do
      {
        if (sz_res == cap_res)
        {
          p_t *tmp = extend(res, sz_res, sz_res);
          delete[] res;
          res = tmp;
          cap_res *= 2;
        }
        res[sz_res++] = first;
        first = shp.next(first);
      }
      while (first != shp.begin());
    }
    catch (...)
    {
      delete[] res;
      throw;
    }
    sz = sz_res;
    *pts = res;
  }

  struct Pt : IDraw
  {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;

  private:
    p_t a;
  };

  struct HSeg : IDraw
  {
    HSeg(int x1, int x2, int y);
    p_t begin() const override;
    p_t next(p_t curr) const override;

  private:
    int x1_, x2_, y_;
  };
}

mahlophe::Pt::Pt(p_t t) :
  a{ t }
{
}

mahlophe::p_t mahlophe::Pt::begin() const
{
  return a;
}

mahlophe::p_t mahlophe::Pt::next(p_t) const
{
  return a;
}

mahlophe::HSeg::HSeg(int x1, int x2, int y) :
  x1_(x1),
  x2_(x2),
  y_(y)
{
  if (x1_ > x2_)
  {
    throw std::invalid_argument("Invalid horizontal segment bounds");
  }
}

mahlophe::p_t mahlophe::HSeg::begin() const
{
  return p_t{ x1_, y_ };
}

mahlophe::p_t mahlophe::HSeg::next(p_t curr) const
{
  if (curr.x < x2_)
  {
    return p_t{ curr.x + 1, y_ };
  }
  return begin();
}

int main()
{
  using namespace mahlophe;
  IDraw *shps[2] = {};
  p_t *dots[2] = {};
  size_t szs[2] = {};
  try
  {
    shps[0] = new Pt(p_t{ 1, 2 });
    shps[1] = new HSeg(0, 2, 5);
    points(*shps[0], &dots[0], szs[0]);
    points(*shps[1], &dots[1], szs[1]);
  }
  catch (...)
  {
    delete[] dots[0];
    delete[] dots[1];
    delete shps[0];
    delete shps[1];
    return 1;
  }
  assert(szs[0] == 1 && "bad points extraction");
  assert((dots[0][0] == p_t{ 1, 2 }) && "bad point inside");
  assert(szs[1] == 3 && "bad segment extraction");
  assert((dots[1][0] == p_t{ 0, 5 }) && (dots[1][1] == p_t{ 1, 5 }) && (dots[1][2] == p_t{ 2, 5 }));

  delete[] dots[0];
  delete[] dots[1];
  delete shps[0];
  delete shps[1];
}
