#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <iostream>
#include <algorithm>
#include <sstream>
#include <string>

class bigint {
    private:
        std::string _digits;
        void _remove_leading_zeros(void);

    public:
        bigint(void);
        bigint(unsigned int value);
        bigint(const std::string& value);
        bigint(const bigint& value);
        ~bigint(void);

        bigint& operator=(const bigint& other);

        bigint operator+(const bigint& other) const;
        bigint& operator+=(const bigint& other);

        bigint operator++(int);
        bigint& operator++(void);

        bigint operator<<(int i) const;
        bigint operator>>(int i) const;
        bigint& operator<<=(int i);
        bigint& operator>>=(int i);
        bigint& operator<<=(const bigint& other);
        bigint& operator>>=(const bigint& other);

        bool operator<(const bigint& other) const;
        bool operator>(const bigint& other) const;
        bool operator==(const bigint& other) const;
        bool operator!=(const bigint& other) const;
        bool operator<=(const bigint& other) const;
        bool operator>=(const bigint& other) const;

        const std::string& getDigits(void) const;
};

std::ostream& operator<<(std::ostream& out, const bigint& b);

#endif


    // std::cout << "(d < a) = " << (d < a) << std::endl;
    // std::cout << "(d > a) = " << (d > a) << std::endl;
    // std::cout << "(d == a) = " << (d == a) << std::endl;
    // std::cout << "(d != a) = " << (d != a) << std::endl;
    // std::cout << "(d == d) = " << (d == d) << std::endl;
    // std::cout << "(d <= a) = " << (d <= a) << std::endl;
    // std::cout << "(d >= a) = " << (d >= a) << std::endl;
    // std::cout << std::endl;

    // bigint x(1234);
    // std::cout << "(x << 2) --> " << (x << 2) << std::endl;
    // std::cout << "(x >>= 2) --> " << (x >>= 2) << std::endl;