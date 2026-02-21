struct PrimeIterator {
  int current{2};
  bool operator!=(int x) const;
  PrimeIterator &operator++();
  int operator*();
};

bool is_prime(int);

struct PrimeRange {
  const int max;
  explicit PrimeRange(int max);
  PrimeIterator begin() const;
  int end() const;
};
