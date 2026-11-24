//
//  ModelNode.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#pragma once
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <vector>
#include "ModelNodePtr.hpp"
#include "ModelMetadataPtr.hpp"

// At the top of ModelNode.hpp (100% portable to non-Apple platforms)
#if __has_include(<swift/bridging>)
#include <swift/bridging>
#define AMF_REF_TYPE SWIFT_IMMORTAL_REFERENCE
#else
#define AMF_REF_TYPE
#endif

namespace AMF {
    
    class AMF_REF_TYPE ModelNode {
    public:
        using ChangeCallback = std::function<void(const ModelNodePtr&)>;
        using RawChangeCallback = void (*)(void* context, ModelNode* changedNode);
        
        void setChangeCallback(ChangeCallback callback) {
            changeCallback_ = std::move(callback);
        }
        
        void setRawChangeCallback(void* context, RawChangeCallback callback) {
            if (callback) {
                changeCallback_ = [context, callback](const ModelNodePtr& node) {
                    callback(context, node.get());
                };
            } else {
                changeCallback_ = nullptr;
            }
        }

        virtual ~ModelNode() = default;
        ModelNode(const ModelNode&) = delete;
        ModelNode& operator=(const ModelNode&) = delete;
        
        uintptr_t address() const { return reinterpret_cast<uintptr_t>(this); }
        
        // Immutable schema identity
        const std::string namespaceID() const { return namespaceID_; }
        const std::string typeID() const { return typeID_; }
        
        // Hierarchy & Metadata
        ModelNodePtr parent() { return parent_.lock(); }
        
        size_t childCount() const { return children_.size(); }
        ModelNodePtr childAt(size_t index) { return children_.at(index); }
        const std::vector<ModelNodePtr>& children() { return children_; }
        
        const std::vector<ModelMetadataPtr> metadatas() { return metadatas_; }
        ConstModelMetadataPtr findMetadata(std::string_view typeID, std::string_view namespaceID = "") const;
        
        // Generic default-namespace metadata value accessors (covers attributes & metadata tags)
        const std::string metadataValue(std::string_view typeID) const;
        void setMetadataValue(std::string_view typeID, std::string value);
        
        // Name convenience accessors
        const std::string name() const { return metadataValue("name"); }
        void setName(std::string name) { setMetadataValue("name", std::move(name)); }
        
        // Text value for ModelMetadata (empty for structural nodes)
        virtual const std::string value() const;
        virtual void setValue(std::string value);
        
    protected:
        template <typename T, typename... Args>
        static std::shared_ptr<T> createInstance(Args&&... args) {
            std::shared_ptr<T> ptr(new T(std::forward<Args>(args)...));
            ptr->self_ = ptr;
            return ptr;
        }
        
        ModelNode(std::string namespaceID, std::string typeID)
        : namespaceID_(std::move(namespaceID)),
        typeID_(std::move(typeID)) {}
        
        void setParent(const ModelNodePtr& newParent);
        virtual void addChild(const ModelNodePtr& child);
        virtual void removeChild(const ModelNodePtr& child);
        
        void notifyChanged(const ModelNodePtr& changedNode);
        virtual void handleDescendantChanged(const ModelNodePtr& changedNode);

    protected:
        ModelNodePtr selfPtr() const { return self_.lock(); }
        
        static void bindSelf(const ModelNodePtr& node) {
            if (node) {
                node->self_ = node;
            }
        }

    private:
        ModelNodeWeakPtr self_;
        ChangeCallback changeCallback_;
        
        friend class ModelFactory;
        const std::string namespaceID_;
        const std::string typeID_;
        ModelNodeWeakPtr parent_;
        std::vector<ModelNodePtr> children_;
        std::vector<ModelMetadataPtr> metadatas_;
        std::string value_;
    };
    
} // namespace AMF
