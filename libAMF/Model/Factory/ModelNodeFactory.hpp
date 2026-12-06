//
//  ModelNodeFactory.hpp
//  testAMF
//
//  Created by Ron Aldrich on 12/5/26.
//

#pragma once
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>

#include "ModelNode.hpp"

namespace AMF {
    
    // Transparent hash/equal allows querying unordered_map/set with std::string_view
    // without allocating a temporary std::string.
    struct StringHash {
        using is_transparent = void;
        size_t operator()(std::string_view sv) const {
            return std::hash<std::string_view>{}(sv);
        }
    };
    
    class ModelNodeFactory {
    public:
        // Constructor function receives the full interned classID
        using CreatorFunc = std::function<ModelNodePtr(std::string_view classID)>;
        
        // Register a known classID (e.g., "<amf>:object" or "myns:metadata:author")
        void registerClass(std::string_view classID, CreatorFunc creator) {
            std::string_view interned = intern(classID);
            registry_[interned] = std::move(creator);
        }
        
        // Main entry point for the XML parser
        ModelNodePtr createNode(std::string_view fullClassID) {
            std::string_view internedID = intern(fullClassID);
            
            // 1. Exact match: {namespaceID}:{typeID}:{subtypeID}
            if (auto it = registry_.find(internedID); it != registry_.end()) {
                return it->second(internedID);
            }
            
            // 2. Fallback match: {namespaceID}:{typeID} (if a subtypeID was present)
            std::string_view baseClassID = stripSubtype(internedID);
            if (baseClassID != internedID) {
                if (auto it = registry_.find(baseClassID); it != registry_.end()) {
                    // Pass full internedID so the fallback instance preserves its subtypeID
                    return it->second(internedID);
                }
            }
            
            // 3. Final fallback: ModelUnknown (parser can then attach raw XML to it)
            return createUnknownNode(internedID);
        }
        
    private:
        // Guarantees stable memory backing for ModelNode::classID_ (std::string_view)
        std::string_view intern(std::string_view sv) {
            auto [it, inserted] = stringPool_.emplace(sv);
            return *it;
        }
        
        // Extracts "{namespaceID}:{typeID}" from "{namespaceID}:{typeID}:{subtypeID}"
        static std::string_view stripSubtype(std::string_view classID) {
            size_t firstColon = classID.find(':');
            if (firstColon == std::string_view::npos) return classID;
            
            size_t secondColon = classID.find(':', firstColon + 1);
            if (secondColon == std::string_view::npos) return classID;
            
            return classID.substr(0, secondColon);
        }
        
        ModelNodePtr createUnknownNode(std::string_view internedID);
        
        std::unordered_set<std::string, StringHash, std::equal_to<>> stringPool_;
        std::unordered_map<std::string_view, CreatorFunc, StringHash, std::equal_to<>> registry_;
    };
}
