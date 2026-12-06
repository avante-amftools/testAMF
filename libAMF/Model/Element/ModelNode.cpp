//
//  ModelNode.cpp
//  testAMF
//
//  Created by Ron Aldrich on 12/5/26.
//

#include "ModelNode.hpp"

namespace AMF {
    const std::string_view ModelNode::namespaceID() const
    {
        // classID up to the first separator.
        
        const auto first = classID_.find(':');
        assert(first != std::string_view::npos && "classID_ must contain at least one ':'");
        
        return classID_.substr(0, first);
    }
    
    const std::string_view ModelNode::typeID() const {
        const auto first = classID_.find(':');
        assert(first != std::string_view::npos && "classID_ must contain at least one ':'");
        
        const auto start = first + 1;
        const auto second = classID_.find(':', start);
        
        if (second == std::string_view::npos) {
            return classID_.substr(start);
        }
        
        // Enforce contract: at most two ':' characters allowed
        assert(classID_.find(':', second + 1) == std::string_view::npos && "classID_ contains too many ':'");
        
        return classID_.substr(start, second - start);
    }
    
    const std::string_view ModelNode::subtypeID() const {
        const auto first = classID_.find(':');
        assert(first != std::string_view::npos && "classID_ must contain at least one ':'");
        
        const auto second = classID_.find(':', first + 1);
        if (second == std::string_view::npos) {
            return {}; // Optional third element is not present
        }
        
        const auto start = second + 1;
        
        // Enforce contract: at most two ':' characters allowed
        assert(classID_.find(':', start) == std::string_view::npos && "classID_ contains too many ':'");
        
        return classID_.substr(start);
    }
    
    const std::string ModelNode::elementID() const
    {
        const auto namespaceID = this->namespaceID();
        const auto typeID = this->typeID();
        
        if (namespaceID == DefaultNamespace) {
            return std::string{typeID};
        }
        
        std::string result;
        result.reserve(namespaceID.size() + 1 + typeID.size());
        result.append(namespaceID);
        result.push_back(':');
        result.append(typeID);
        return result;
    }
}

