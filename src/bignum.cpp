#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "../include/bignum.h"
#include <vector>

#define BIGNUM_DIGIT_MAX 0xffffffff
#define KARATSUBA_THRESHOLD 100

bignum::bignum()
{
    digits.push_back(0);
}

bignum::bignum(const bignum& b)
{
    digits = b.digits;
}
bignum::bignum(const std::vector<uint32_t>& digits)
{
    this->digits = digits;
}
bool bignum::operator<(const bignum& rhs) const
{
    if(digits.size() != rhs.digits.size())
        return digits.size() < rhs.digits.size();
    auto i = digits.rbegin();
    auto j = rhs.digits.rbegin();
    while(i != digits.rend())
    {
        if(*i < *j)
            return true;
        if(*i > *j)
            return false;
        //equal digits, proceed with comparing next digits
        i++;
        j++;
    }
    return false;
}

bool bignum::operator>(const bignum& rhs) const
{
    if(digits.size() != rhs.digits.size())
        return digits.size() > rhs.digits.size();
    auto i = digits.rbegin();
    auto j = rhs.digits.rbegin();
    while(i != digits.rend())
    {
        if(*i > *j)
            return true;
        if(*i < *j)
            return false;
        //equal digits, proceed with comparing next digits
        i++;
        j++;
    }
    return false;
}
bool bignum::operator<=(const bignum& rhs) const
{
    return !(this->operator>(rhs));
}
bool bignum::operator>=(const bignum& rhs) const
{
    return !(this->operator<(rhs));
}
bool bignum::isOne() const
{
    return digits.size() == 1 && digits[0] == 1;
}
bool bignum::isZero() const
{
    return digits.size() == 1 && digits[0] == 0;
}
void bignum::add(const bignum& rhs)
{
    size_t i = 0;
    bool carry = false;
    while(i < digits.size() && i < rhs.digits.size())
    {
        uint64_t sum = (uint64_t)digits[i] + rhs.digits[i] + (uint64_t)carry; 
        digits[i] = sum & BIGNUM_DIGIT_MAX; // sum % base (same as sum % 10 in decimal, except the base here is 2^32)
        carry = sum & 0x100000000;
        i++;
    }
    while(i < digits.size())
    {
        uint64_t sum = (uint64_t)digits[i] + (uint64_t)carry; 
        digits[i] = sum & BIGNUM_DIGIT_MAX; // sum % base (same as sum % 10 in decimal, except the base here is 2^32)
        carry = sum & 0x100000000;
        i++;
    }
    while(i < rhs.digits.size())
    {
        uint64_t sum = (uint64_t)rhs.digits[i] + (uint64_t)carry;
        digits.push_back(sum & BIGNUM_DIGIT_MAX);
        carry = sum & 0x100000000;
        i++;
    }
    if(carry)
        digits.push_back(1);
}
void bignum::sub(const bignum& rhs)
{
    if(this->operator<(rhs))
    {
        *this = rhs - *this;
        return;
    }
    bool borrow = false;
    size_t i = 0;
    size_t zeros = 0; // to count removable zeros 
    while(i < digits.size() && i < rhs.digits.size())
    {
        int64_t r = (int64_t)digits[i] - rhs.digits[i] - borrow;
        borrow = (r < 0);
        r += (borrow) ? (int64_t)BIGNUM_DIGIT_MAX + 1 : 0;
        digits[i] = r;
        zeros = (digits[i]) ? 0 : zeros + 1;
        i++;
    }
    while(borrow && i < digits.size())
    {
        borrow = !(digits[i]);
        digits[i] = (borrow) ? BIGNUM_DIGIT_MAX : digits[i] - 1;
        zeros = (digits[i]) ? 0 : zeros+1;
        i++;
    }
    if(i == digits.size() && zeros < digits.size())
        digits.erase(digits.end() - zeros, digits.end());
}
void bignum::lshift(bool carryin)
{
    uint32_t mask = carryin;
    //   ff ff ff ff
    // 0x10 00 00 00
    for(size_t i = 0; i < digits.size(); i++)
    {
        bool next_carry = digits[i] & 0x10000000;
        digits[i] = (digits[i] << 1) | mask;
        mask = next_carry;
    }
}
bool bignum::rshift()
{
    bool carry = 0;
    uint32_t mask = 0x10000000;
    for(auto it = digits.rbegin(); it != digits.rend(); it++)
    {
        bool next_carry = (*it) & mask;
        (*it) = ((*it) >> 1) | ((carry) ? mask : 0);
        carry = next_carry;
    }
    return carry;
}
bignum bignum::operator+(const bignum& rhs) const
{
    bignum result = *this;
    result.add(rhs);
    return result;
}
bignum bignum::operator-(const bignum& rhs) const
{
    if(this->operator<(rhs))
        return rhs - (*this);
    bignum result = *this;
    result.sub(rhs);
    return result;
}
bignum bignum::karatsuba(const bignum& X, const bignum& Y) const
{
    if(X.digits.size() + Y.digits.size()  < KARATSUBA_THRESHOLD)
    {
        return X*Y;
    }
    size_t l1 = X.digits.size();
    size_t l2 = Y.digits.size();
    size_t m1 = l1/2;
    size_t m2 = l2/2;

    size_t m = (m1 > m2) ? m1 : m2;
    static std::vector<uint32_t> zero_vec = {0};

    // a = X[m:l1]
    // b = X[0:m]

    bignum b((m >= l1) ? zero_vec : std::vector<uint32_t>{X.digits.begin(), X.digits.begin() + m});
    bignum a((m >= l1) ? zero_vec : std::vector<uint32_t>{X.digits.begin() + m, X.digits.end()});
    
    // c = Y[m:l2]
    // d = Y[0:m]
    
    bignum d((m >= l2) ? zero_vec : std::vector<uint32_t>{Y.digits.begin(), Y.digits.begin() + m});
    bignum c((m >= l2) ? zero_vec : std::vector<uint32_t>{Y.digits.begin() + m, Y.digits.end()});

    // X = a x (BASE ^ m) + b
    // Y = c x (BASE ^ m) + d
    // X x Y = ac(BASE ^ 2m) + (ad + bc)(BASE ^ m) + bd
    bignum ac = karatsuba(a, c);
    bignum bd = karatsuba(b, d);
    bignum ad_plus_bc = karatsuba(a + b,  c + d) - ac - bd;
    ac.digits.insert(ac.digits.begin(), 2 * m, 0);
    ad_plus_bc.digits.insert(ad_plus_bc.digits.begin(), m, 0);

    bignum r = ac + ad_plus_bc + bd;
    return r;
}
bignum bignum::operator*(const bignum& rhs) const
{
    if(digits.size() + rhs.digits.size() >= KARATSUBA_THRESHOLD)
    {
        return karatsuba(*this, rhs);
    }
    bignum result;
    bignum tmp;
    for(size_t i = 0; i < digits.size(); i++)
    {
        tmp.digits.clear();
        tmp.digits.insert(tmp.digits.begin(), i, 0);
        uint32_t carry = 0;
        for(size_t j = 0; j < rhs.digits.size(); j++)
        {
            uint64_t a = digits[i];
            uint64_t b = rhs.digits[j];
            uint64_t r = a * b + carry; // digit_max * digit_max + digit_max - 1 < uint64_max
            tmp.digits.push_back(r & BIGNUM_DIGIT_MAX);
            carry = (r >> 32);
        }
        if(carry)
            tmp.digits.push_back(carry);
        result.add(tmp);
    }
    return result;
}

bignum bignum::operator/(const bignum& rhs) const
{
    bignum result;
    return result;
}

void bignum::print_hex() const
{
    if(digits.size() < 1)
        return;
    auto it = digits.rbegin();
    printf("0x%x",(*it));
    it++;
    while( it != digits.rend())
    {
        printf("%08x",(*it));
        it++;
    }
    printf("\n");
}

const std::vector<uint32_t>& bignum::get_limbs()
{
    return digits;
}

