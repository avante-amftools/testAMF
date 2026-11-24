//
//  ModelRootPtr.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#pragma once
#include <memory>

namespace AMF {
    class ModelRoot;
    typedef std::shared_ptr<ModelRoot> ModelRootPtr;
    typedef std::shared_ptr<const ModelRoot> ConstModelRootPtr;
}
