//
//  /usr/local/opt/llvm/bin/clang-tidy  -header-filter=.* --checks=.* *cpp -- -I/Users/rhage/Git_Local/thread/include -I/Users/rhage/Git_Local/parts/include  -std=c++20
//

#include <iostream>
#include <memory>

import cpp20;

#ifdef GSL_ON
// GNU Scientific Library
#include <gsl/gsl_vector.h>
#endif

namespace cpp11 { void main(); }
namespace cpp17 { void main(); }

using GslVector = std::unique_ptr<
    gsl_vector,
    decltype(&gsl_vector_free)
>;

int main(int /*argc*/, const char * /*argv*/[])
{

#ifdef GSL_ON
    std::cout << "gsl on !!\n";
    {
        GslVector v{gsl_vector_alloc(5), &gsl_vector_free};
        
        gsl_vector_set(v.get(), 0, 42.0); // element0 = 42.0
    }
#endif

    cpp11::main();
    cpp17::main();
    cpp20::main();

    return 0;
}
