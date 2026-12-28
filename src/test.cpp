#include "../include/bignum.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
void test_multiplication()
{
    bignum a({0xfffffff});
    bignum i({0xfffffff});
    bignum c = a * i;
    const std::vector<uint32_t>& limbs = c.get_limbs();
    assert(limbs == std::vector<uint32_t>{0xe0000001, 0xffffff });
}
void test_sub1()
{
    bignum x({0x00000001, 0xfffffffe });
    bignum y({0x1});
    bignum z({0x00000004, 0xfffffffc });
    bignum r = (x-y-z);
    auto limbs = r.get_limbs();
    assert(limbs == std::vector<uint32_t>{0xfffffffc, 0x1});
}
void test_sub2()
{
    bignum x({ 0x00000004, 0xfffffffc,  0xfffffffc, 0x00000001, 0x1  });
    bignum y({0x00000001, 0x00000000, 0xfffffffe,  0xffffffff   });
    bignum z({ 0x00000001, 0xfffffffe});
    bignum r = x - y - z;
    auto limbs = r.get_limbs();
    assert(limbs == std::vector<uint32_t>{0x00000002, 0xfffffffe, 0xfffffffd, 0x1  });
}
void run_tests()
{
    test_sub1();
    test_sub2();
    test_multiplication();

}
int main(int argc, const char* argv[])
{
    run_tests();
    if(argc != 2)
        return 0;
    // -  - 
    int N = atoi(argv[1]);
    std::vector<uint32_t> vec;
    // 0xf ff ff ff 0x0f ff ff ff
    for(int i = 1; i <= N; i++)
    {
        vec.push_back(0xffffffff);
    }

    bignum a(vec);
    bignum b(vec);
    bignum c = a * b;
    c.print_hex();
}
