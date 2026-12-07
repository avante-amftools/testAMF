//
//  ModelRoot.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#pragma once
#include <string>
#include <string_view>
#include <unordered_set>
#include "ModelArray.hpp"
#include "ModelRootPtr.hpp"

namespace AMF {
    class AMF_REF_TYPE ModelRoot : public ModelArray {
    private:
        typedef ModelArray super;
        
        struct StringHash {
            using is_transparent = void;
            size_t operator()(std::string_view sv) const {
                return std::hash<std::string_view>{}(sv);
            }
        };
        
        // Held in a helper base so it initializes before ModelArray and destroys AFTER ModelArray
        struct PoolHolder {
            std::unordered_set<std::string, StringHash, std::equal_to<>> pool_;
        };
        
    public:
        static constexpr std::string_view ClassID = "<amf>:amf";
        
        static ModelRootPtr create() {
            return ModelRootPtr(new ModelRoot());
        }
        
        static ModelNodePtr asModelNode(const ModelRootPtr& root) { return root; }
        
        // Interns a dynamic classID for the lifetime of this ModelRoot document
        std::string_view internClassID(std::string_view rawClassID) {
            auto [it, inserted] = holder_.pool_.emplace(rawClassID);
            return *it;
        }
        
    protected:
        ModelRoot(const std::string_view classID = ClassID)
        : super(classID) {}
        
    private:
        PoolHolder holder_;
    };
}
