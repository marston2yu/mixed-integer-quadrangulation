#ifndef GLOBAL_MACRO_H
#define GLOBAL_MACRO_H
#include <iostream>
#define TRY_CATCH_READ(func, error_msg)                              \
    try {                                                                      \
        func;                                                        \
    } catch (const std::exception &e) {                                        \
        std::cout << error_msg << ": " << e.what() << std::endl;               \
    }
#endif // GLOBAL_MACRO_H
