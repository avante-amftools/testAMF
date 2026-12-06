//
//  ModelArray.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#pragma once
#include <vector>
#include "ModelNode.hpp"
#include "ModelArrayPtr.hpp"

#pragma once
#include <vector>
#include "ModelNode.hpp"
#include "ModelArrayPtr.hpp"

namespace AMF {
    
    class AMF_REF_TYPE ModelArray : public ModelNode {
    public:
        static ConstModelArrayPtr cast(const ConstModelNodePtr& node) {
            return std::dynamic_pointer_cast<const ModelArray>(node);
        }
        static ModelArrayPtr cast(const ModelNodePtr& node) {
            return std::dynamic_pointer_cast<ModelArray>(node);
        }
                
        size_t count() const { return items_.size(); }
        ConstModelNodePtr at(size_t index) const { return items_.at(index); }
        
    protected:
        friend class ModelFactory;
        ModelArray(std::string namespaceID, std::string typeID)
        : ModelNode(std::move(namespaceID), std::move(typeID)) {}
        
    private:
        std::vector<ModelNodePtr> items_;
    };
    
} // namespace AMF
