#include <cstdio>
#include <utility>

template <typename T> class unique_ptr
{
  private:
    T* ptr;

  public:
    explicit unique_ptr(T* p = nullptr) noexcept : ptr(p)
    {
    }

    ~unique_ptr()
    {
        delete ptr;
    }

    unique_ptr(const unique_ptr& other) = delete; /* delete copy constructor */

    unique_ptr& operator=(const unique_ptr& other) = delete; /* delete copy assignmnet */

    unique_ptr(unique_ptr&& other) noexcept : ptr(other.ptr)
    {
        other.ptr = nullptr;
    }

    unique_ptr& operator=(unique_ptr&& other) noexcept
    {
        if (this != &other)
        {
            reset(other.release());
        }
        return *this;
    }

    T& operator*() const noexcept
    {
        return *ptr;
    }

    T* operator->() const noexcept
    {
        return ptr;
    }

    T* get() const noexcept
    {
        return ptr;
    }

    T* release() noexcept
    {
        T* temp = ptr;
        ptr     = nullptr;
        return temp;
    }

    explicit operator bool() const noexcept
    {
        return nullptr != ptr;
    }

    void reset(T* p = nullptr) noexcept
    {
        if (ptr != p)
        {
            T* old = ptr;
            ptr    = p;
            delete old;
        }
    }
};

int main()
{
    unique_ptr<int> ptr(new int(10));
    unique_ptr<int> p;

    p = std::move(ptr);

    printf("P: %d\n", *p);

    return 0;
}
