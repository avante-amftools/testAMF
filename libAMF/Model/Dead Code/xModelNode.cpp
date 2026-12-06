//
//  ModelNode.cpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#include "ModelNode.hpp"
#include "ModelMetadata.hpp"
#include <algorithm>
#include <string_view>

namespace AMF {
    
    namespace {
        const std::string kEmptyString;
    }
    
    ConstModelMetadataPtr ModelNode::findMetadata(std::string_view typeID, std::string_view namespaceID) const {
        for (const auto& meta : metadatas_) {
            if (meta->namespaceID() == namespaceID && meta->typeID() == typeID) {
                return meta;
            }
        }
        return nullptr;
    }
    
    const std::string ModelNode::metadataValue(std::string_view typeID) const {
        if (auto meta = findMetadata(typeID, kDefaultNamespaceID)) {
            return meta->value();
        }
        return kEmptyString;
    }
    
    void ModelNode::setMetadataValue(std::string_view typeID, std::string value) {
        for (const auto& meta : metadatas_) {
            if (meta->namespaceID() == kDefaultNamespaceID && meta->typeID() == typeID) {
                meta->setValue(std::move(value));
                return;
            }
        }
        
        // 1. Construct with immutable identity
        auto meta = ModelMetadata::create(
                                          std::string(kDefaultNamespaceID),
                                          std::string(typeID)
                                          );
        // 2. Attach to parent
        meta->setParent(selfPtr());
        // 3. Set mutable state
        meta->setValue(std::move(value));
    }

    void ModelNode::setParent(const ModelNodePtr& newParent) {
        ModelNodePtr currentParent = parent_.lock();
        if (currentParent == newParent) {
            return;
        }
        
        ModelNodePtr self = selfPtr();
        
        if (currentParent) {
            currentParent->removeChild(self);
        }
        
        parent_ = newParent;
        
        if (newParent) {
            newParent->addChild(self);
        }
    }
    
    void ModelNode::addChild(const ModelNodePtr& child) {
        if (!child) return;
        
        children_.push_back(child);
        
        if (auto metadata = ModelMetadata::cast(child)) {
            metadatas_.push_back(metadata);
        }
        
        notifyChanged(selfPtr());
    }

    void ModelNode::removeChild(const ModelNodePtr& child) {
        if (!child) return;
        
        auto it = std::find(children_.begin(), children_.end(), child);
        if (it != children_.end()) {
            children_.erase(it);
        }
        
        if (auto metadata = ModelMetadata::cast(child)) {
            auto metaIt = std::find(metadatas_.begin(), metadatas_.end(), metadata);
            if (metaIt != metadatas_.end()) {
                metadatas_.erase(metaIt);
            }
        }
        
        notifyChanged(selfPtr());
    }
    
    void ModelNode::notifyChanged(const ModelNodePtr& changedNode) {
        handleDescendantChanged(changedNode);
    }
    
    void ModelNode::handleDescendantChanged(const ModelNodePtr& changedNode) {
        if (changeCallback_) {
            changeCallback_(changedNode);
        }
        if (auto p = parent_.lock()) {
            p->handleDescendantChanged(changedNode);
        }
    }

    const std::string ModelNode::value() const
    {
        return value_;
    }

    void ModelNode::setValue(std::string value) {
        if (value_ == value) {
            return;
        }
        value_ = std::move(value);
        notifyChanged(selfPtr());
    }

} // namespace AMF
