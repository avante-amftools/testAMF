//
//  ModelRoot.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#pragma once
#include <string>
#include "ModelArray.hpp"
#include "ModelRootPtr.hpp"

namespace AMF {
    
    class AMF_REF_TYPE ModelRoot : public ModelArray {
    private:
        typedef ModelArray super;
        
    public:
        static constexpr std::string_view ClassID = "amf";
        
        // "Magic" downcasting for swift.
        
        static ModelNodePtr asModelNode(const ModelRootPtr& root) { return root; }

        // Attribute accessors
            
        /*
        const std::string unit() const { return metadataValue("unit"); }
        void setUnit(std::string unit) { setMetadataValue("unit", std::move(unit)); }
        
        const std::string version() const { return metadataValue("version"); }
        void setVersion(std::string version) { setMetadataValue("version", std::move(version)); }
         */
                
    protected:
        ModelRoot(const std::string_view classID = ClassID)
        : super(classID) { }
    };
    
} // namespace AMF
