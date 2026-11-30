struct p_t { int x, y; };
struct IDraw {
  virtual p_t begin() = 0;
  virtual p_t next(p_t curr) = 0;
  virtual ~IDraw() = default;
};

int main()
{}
