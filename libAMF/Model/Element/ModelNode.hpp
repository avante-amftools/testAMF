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

// If the environment supports swift, make sure our classes also support it.

#if __has_include(<swift/bridging>)
#include <swift/bridging>
#define AMF_REF_TYPE SWIFT_IMMORTAL_REFERENCE
#else
#define AMF_REF_TYPE
#endif

namespace AMF {
    // The namespace used for elements which are fully described within the AMF specification.
    
    constexpr std::string_view DefaultNamespace = "<amf>";
    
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
        
        // No copy constructor.
        ModelNode(const ModelNode&) = delete;
        
        // No assignment operator.
        ModelNode& operator=(const ModelNode&) = delete;
        
        // Object identity (for default sorting).
        //   Question: Should we be overloading comparison operators for this?
        
        uintptr_t address() const { return reinterpret_cast<uintptr_t>(this); }
        
        // Immutable schema identity
        
        // classID is a string of the form {namespaceID}:{typeID}:{subtypeID}
        //  with :{subtypeID} being optional.
        //
        // classIDs are used within the class factory to determine which object
        //  class is to be constructed.
        //
        //  TBD: There may be certain cases in which the type of object required
        //       is also determined by the object's location in the AMF document
        //       heirarchy, so we may need the object factory to be able to take
        //       this into consideration.
        //
        //  in the case of the default <amf> namespace, {subtypeID} will be unused.
        //  in the case of other namespaces, {subtypeID} will be optional, allowing
        //  <{namespace}:metadata> to be subclassed.
        
        const std::string_view classID() const { return classID_; }
        
        const std::string_view namespaceID() const;
        
        const std::string_view typeID() const;
        
        const std::string_view subtypeID() const;
        
        // classID converted to an element name, suitable for encoding
        //  into an AMF document.  {namespace} is stripped if == <amf>.
        //  {subtypeID} is stripped always.
        
        //  Note: This method is also used when constructing the outline view,
        //        to display the basic structure of an AMF document.
        
        const std::string elementID() const;
        
        // When constructing the outline view, sub-classes can annotate
        //  the view with an optional title, which if provided be appended to
        //  the elementID as " ({title})".
        
        virtual const std::string title()
        { return ""; }
        
    protected:
        ModelNode(const std::string_view classID)
        : classID_(std::move(classID)) { }
        
    private:
        ChangeCallback changeCallback_;

        const std::string_view classID_;
    };
}
