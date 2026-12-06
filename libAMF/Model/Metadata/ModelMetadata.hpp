//
//  ModelMetadata.hpp
//  testAMF
//
//  Created by Ron Aldrich on 12/5/26.
//
//  Represents metadata in the AMF document.
//      This data can be attributes (such as <object> objectID),
//      standard metadata elements (such as <metadata>), or
//      custom metadata elements (such as <custom:metadata>).
//
//  Note: ModelAttribute descends from this class, rather than from ModelNode
//      so that attributes can be edited by the user along side of standard metadata.
//

#pragma once

#include "ModelNode.hpp"
#include "ModelMetadataPtr.hpp"

namespace AMF
{
    class AMF_REF_TYPE ModelMetadata : public ModelNode {
    private:
        typedef ModelNode super;
    public:
        
    private:
        ModelMetadata(const std::string_view classID)
        : super(classID) { }
    };
}
