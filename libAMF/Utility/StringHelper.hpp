//
//  StringHelper.hpp
//  testAMF
//
//  Created by Ron Aldrich on 12/6/26.
//

#pragma once

#include <string>
#include <string_view>

namespace AMF {
    struct StringHelper {
        static std::string toString(std::string_view sv) {
            return std::string(sv);
        }
    };
}

