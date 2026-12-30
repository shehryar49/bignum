#include <stdint.h>
#include <vector>

class bignum 
{
private:
    std::vector<uint32_t> digits;
    bool sign;
    bignum karatsuba(const bignum&, const bignum&) const;
public:
    bignum();
    bignum(const bignum&);
    bignum(const std::vector<uint32_t>&);
    bignum operator+(const bignum&) const;
    bignum operator-(const bignum&) const;
    bignum operator/(const bignum&) const;
    bignum operator*(const bignum&) const;
    bool operator<(const bignum&) const;
    bool operator<=(const bignum&) const;
    bool operator>(const bignum&) const;
    bool operator>=(const bignum&) const;
    bool isOne() const;
    bool isZero() const;

    // Inplace updates (no new bignums created)
    void increment();
    void add(const bignum& rhs);
    void sub(const bignum& rhs);
    void lshift(bool carryin = false);
    bool rshift();

    void print_hex() const;
    const std::vector<uint32_t>& get_limbs(); //for testing only
};
