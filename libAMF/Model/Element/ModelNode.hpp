//
//  ModelNode.hpp
//  testAMF
//
//  Created by Ron Aldrich on 12/5/26.
//

#pragma once
#include <cassert>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <vector>
#include "ModelNodePtr.hpp"

#if __has_include(<swift/bridging>)
#include <swift/bridging>
#define AMF_REF_TYPE SWIFT_IMMORTAL_REFERENCE
#else
#define AMF_REF_TYPE
#endif

namespace AMF {
    constexpr std::string_view DefaultNamespace = "<amf>";
    
    class AMF_REF_TYPE ModelNode {
        friend class ModelArray;
        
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
        
        // No copy constructor or assignment operator.
        ModelNode(const ModelNode&) = delete;
        ModelNode& operator=(const ModelNode&) = delete;
        
        // Object identity
        uintptr_t address() const { return reinterpret_cast<uintptr_t>(this); }
        
        // Tree hierarchy
        ModelNodePtr selfPtr() const { return self_.lock(); }
        ModelNodePtr parent() const { return parent_.lock(); }
        
        // Immutable schema identity
        const std::string_view classID() const { return classID_; }
        const std::string_view namespaceID() const;
        const std::string_view typeID() const;
        const std::string_view subtypeID() const;
        const std::string elementID() const;
        
        // Mutable content & UI presentation
        std::string value() const { return value_; }
        
        void setValue(std::string newValue) {
            if (value_ == newValue) return;
            value_ = std::move(newValue);
            notifyChanged();
        }
        
        virtual const std::string title() const {
            return value_;
        }
        
    protected:
        ModelNode(const std::string_view classID)
        : classID_(classID) { }
        
        // Helper for subclass factory methods to bind self_ upon shared_ptr creation
        template <typename T, typename... Args>
        static std::shared_ptr<T> makeNode(Args&&... args) {
            std::shared_ptr<T> ptr(new T(std::forward<Args>(args)...));
            ptr->self_ = ptr;
            return ptr;
        }
        
        void setParent(const ModelNodePtr& newParent) {
            parent_ = newParent;
        }
        
        void notifyChanged() {
            ModelNodePtr self = self_.lock();
            if (!self) return;
            
            ModelNodePtr current = self;
            while (current) {
                if (current->changeCallback_) {
                    current->changeCallback_(self);
                }
                current = current->parent_.lock();
            }
        }
        
    private:
        ChangeCallback changeCallback_;
        const std::string_view classID_;
        ModelNodeWeakPtr self_;
        ModelNodeWeakPtr parent_;
        std::string value_;
    };
}
