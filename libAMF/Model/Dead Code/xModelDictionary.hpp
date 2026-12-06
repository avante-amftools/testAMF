//
//  ModelDictionary.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#pragma once
#include <set>
#include <string_view>
#include <tuple>
#include <vector>
#include "ModelNode.hpp"
#include "ModelDictionaryPtr.hpp"

namespace AMF {
    
    struct NodeLookupKey {
        std::string_view namespaceID;
        std::string_view typeID;
    };
    
    struct NodeComparator {
        using is_transparent = void;
        
        bool operator()(const ModelNodePtr& a, const ModelNodePtr& b) const {
            return std::tie(a->namespaceID(), a->typeID()) < std::tie(b->namespaceID(), b->typeID());
        }
        bool operator()(const ModelNodePtr& a, const NodeLookupKey& k) const {
            return std::tie(a->namespaceID(), a->typeID()) < std::tie(k.namespaceID, k.typeID);
        }
        bool operator()(const NodeLookupKey& k, const ModelNodePtr& b) const {
            return std::tie(k.namespaceID, k.typeID) < std::tie(b->namespaceID(), b->typeID());
        }
    };
    
    class AMF_REF_TYPE ModelDictionary : public ModelNode {
    public:
        using SetType = std::set<ModelNodePtr, NodeComparator>;
        
        static ConstModelDictionaryPtr cast(const ConstModelNodePtr& node) {
            return std::dynamic_pointer_cast<const ModelDictionary>(node);
        }
        static ModelDictionaryPtr cast(const ModelNodePtr& node) {
            return std::dynamic_pointer_cast<ModelDictionary>(node);
        }
                
        std::vector<ConstModelNodePtr> allEntries() const {
            return {entries_.begin(), entries_.end()};
        }
        
        ConstModelNodePtr find(std::string_view namespaceID, std::string_view typeID) const {
            auto it = entries_.find(NodeLookupKey{namespaceID, typeID});
            return it != entries_.end() ? *it : nullptr;
        }
        
    private:
        friend class ModelFactory;
        ModelDictionary(std::string namespaceID, std::string typeID)
        : ModelNode(std::move(namespaceID), std::move(typeID)) {}
        
        SetType entries_;
    };
    
} // namespace AMF

