//
//  ModelMetadata.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#pragma once
#include <string>
#include "ModelNode.hpp"
#include "ModelMetadataPtr.hpp"

namespace AMF {
    constexpr std::string_view kDefaultNamespaceID = "";
    constexpr std::string_view kNameMetadataTypeID = "name";

    class AMF_REF_TYPE ModelMetadata : public ModelNode {
    public:
        static ModelMetadataPtr create(std::string namespaceID, std::string typeID) {
            return createInstance<ModelMetadata>(std::move(namespaceID), std::move(typeID));
        }

        static ModelNodePtr toNode(const ModelMetadataPtr& meta) { return meta; }
        
        static ConstModelMetadataPtr cast(const ConstModelNodePtr& node) {
            return std::dynamic_pointer_cast<const ModelMetadata>(node);
        }
        static ModelMetadataPtr cast(const ModelNodePtr& node) {
            return std::dynamic_pointer_cast<ModelMetadata>(node);
        }
        
    private:
        friend class ModelNode;
        friend class ModelFactory;
        ModelMetadata(std::string namespaceID, std::string typeID)
        : ModelNode(std::move(namespaceID), std::move(typeID)) {}
    };
    
} // namespace AMF
