//
//  ModelMetadataPtr.hpp
//  testAMF
//
//  Created by Ron Aldrich on 12/5/26.
//

namespace AMF {
    class ModelMetadata;
    typedef std::shared_ptr<ModelMetadata> ModelMetadataPtr;
    typedef std::shared_ptr<const ModelMetadata> ConstModelMetadataPtr;
    typedef std::weak_ptr<ModelMetadata> ModelMetadataWeakPtr;
    typedef std::weak_ptr<const ModelMetadata> ConstModelMetadataWeakPtr;
}
