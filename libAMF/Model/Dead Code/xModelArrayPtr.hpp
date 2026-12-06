//
//  ModelArrayPtr.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#pragma once
#include <memory>

namespace AMF {
    class ModelArray;
    typedef std::shared_ptr<ModelArray> ModelArrayPtr;
    typedef std::shared_ptr<const ModelArray> ConstModelArrayPtr;
}

