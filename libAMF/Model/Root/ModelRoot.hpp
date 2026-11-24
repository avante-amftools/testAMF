//
//  ModelRoot.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#pragma once
#include <string>
#include "ModelNode.hpp"
#include "ModelRootPtr.hpp"

namespace AMF {
    
    class AMF_REF_TYPE ModelRoot : public ModelNode {
    public:
        static ModelRootPtr create(std::string unit = "millimeter", std::string version = "1.2") {
            auto root = createInstance<ModelRoot>();
            root->setMetadataValue("unit", std::move(unit));
            root->setMetadataValue("version", std::move(version));
            return root;
        }

        static ModelNodePtr toNode(const ModelRootPtr& root) { return root; }
                
        const std::string unit() const { return metadataValue("unit"); }
        void setUnit(std::string unit) { setMetadataValue("unit", std::move(unit)); }
        
        const std::string version() const { return metadataValue("version"); }
        void setVersion(std::string version) { setMetadataValue("version", std::move(version)); }
                
    protected:
        friend class ModelNode;

        ModelRoot() : ModelNode("", "amf") {}
    };
    
} // namespace AMF
