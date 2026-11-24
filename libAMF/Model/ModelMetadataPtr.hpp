//
//  ModelMetadataPtr.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

namespace AMF {
    class ModelMetadata;
    typedef std::shared_ptr<ModelMetadata> ModelMetadataPtr;
    typedef std::shared_ptr<const ModelMetadata> ConstModelMetadataPtr;
}
