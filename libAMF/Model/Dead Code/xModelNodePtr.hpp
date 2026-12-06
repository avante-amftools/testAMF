//
//  ModelNodePtr.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#pragma once
#include <memory>

namespace AMF {
    class ModelNode;
    typedef std::shared_ptr<ModelNode> ModelNodePtr;
    typedef std::shared_ptr<const ModelNode> ConstModelNodePtr;
    typedef std::weak_ptr<ModelNode> ModelNodeWeakPtr;
    typedef std::weak_ptr<const ModelNode> ConstModelNodeWeakPtr;
}
