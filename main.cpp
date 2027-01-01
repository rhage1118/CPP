//
//  /usr/local/opt/llvm/bin/clang-tidy  -header-filter=.* --checks=.* *cpp -- -I/Users/rhage/Git_Local/thread/include -I/Users/rhage/Git_Local/parts/include  -std=c++20
//

#include <iostream>

import cpp20;

#ifdef GSL_ON
// GNU Scientific Library
#include <gsl/gsl_sf_bessel.h>
#endif

namespace cpp11 { void main(); }
namespace cpp17 { void main(); }

int main(int /*argc*/, const char * /*argv*/[])
{

#ifdef GSL_ON
    double y = gsl_sf_bessel_J0 (5);
    std::cout << "gsl y=" << y << "\n";
#endif

    cpp11::main();
    cpp17::main();
    cpp20::main();

    return 0;
}
