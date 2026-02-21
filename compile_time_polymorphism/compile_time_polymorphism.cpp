

#include <cstdio>
#include <utility>
 
template <typename T> struct SimpleUniquePointer {
private:
  T *pointer;

public:
  SimpleUniquePointer() = default;
  // Constructor
  SimpleUniquePointer(T *pointer) : pointer{pointer} {}
  // Copy constructor
  SimpleUniquePointer(const SimpleUniquePointer &) = delete;
  // Copy assignment
  SimpleUniquePointer &operator=(const SimpleUniquePointer &other) = delete;
  
  
  // Move constructor
  SimpleUniquePointer(SimpleUniquePointer &&other) : pointer{other.pointer} {
    other.pointer = nullptr;
  }
  // Move assignment
  SimpleUniquePointer &operator=(SimpleUniquePointer &&other) {
    if (pointer)
      delete pointer;
    pointer = other.pointer;
    other.pointer = nullptr;
    return *this;
  }
  // Destructor
  ~SimpleUniquePointer() {
    if (pointer)
      delete pointer;
  }

  T *get() { return pointer; }
};

struct Tracer {

private:
  int tag;

public:
  static int counter;
  Tracer() : tag{(counter++)} { printf("tracer %d initialized.\n", tag); }
  ~Tracer() { printf("tracer %d destroyed.\n", tag); }
};
int Tracer::counter{0};

int main() {
  auto su_ptr = SimpleUniquePointer<Tracer>{new Tracer{}};
  auto su_ptr2 = std::move(su_ptr);
}
