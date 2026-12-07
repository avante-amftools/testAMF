//
//  ModelUnknown.hpp
//  libAMF
//
//  Created by Ron Aldrich on 12/6/26.
//
//  Represents unrecognized elements found in an AMF document so the
//      user interface can provide a warning to the user, allow the user
//      to review the unrecognized elements, and to either remove them or
//      save them unchanged in a revised document.

#pragma once
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "ModelNode.hpp"

namespace AMF {
    class ModelUnknown;
    using ModelUnknownPtr = std::shared_ptr<ModelUnknown>;
    using ConstModelUnknownPtr = std::shared_ptr<const ModelUnknown>;
    
    class AMF_REF_TYPE ModelUnknown : public ModelNode {
    private:
        typedef ModelNode super;
        
    public:
        using AttributeList = std::vector<std::pair<std::string, std::string>>;
        
        static ConstModelUnknownPtr cast(const ConstModelNodePtr& node) {
            return std::dynamic_pointer_cast<const ModelUnknown>(node);
        }
        
        static ModelUnknownPtr cast(const ModelNodePtr& node) {
            return std::dynamic_pointer_cast<ModelUnknown>(node);
        }
        
        static ModelUnknownPtr create(std::string_view classID,
                                      AttributeList attributes = {},
                                      std::string rawInnerXML = "") {
            return makeNode<ModelUnknown>(classID, std::move(attributes), std::move(rawInnerXML));
        }
        
        const AttributeList& attributes() const { return attributes_; }
        
        // Zero-copy view into the owned std::string buffer
        std::string_view rawInnerXML() const { return rawInnerXML_; }
        
        bool isNonConformant() const { return true; }
        
        const std::string title() const override {
            return "[Non-Conformant]";
        }
        
    private:
        friend class ModelNode;
        
        ModelUnknown(std::string_view classID, AttributeList attributes, std::string rawInnerXML)
        : super(classID),
        attributes_(std::move(attributes)),
        rawInnerXML_(std::move(rawInnerXML)) {}
        
        AttributeList attributes_;
        std::string rawInnerXML_;
    };
}

