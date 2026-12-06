//
//  ModelArrayPtr.hpp
//  testAMF
//
//  Created by Ron Aldrich on 12/5/26.
//

namespace AMF {
    class ModelArray;
    typedef std::shared_ptr<ModelArray> ModelArrayPtr;
    typedef std::shared_ptr<const ModelArray> ConstModelArrayPtr;
    typedef std::weak_ptr<ModelArray> ModelArrayWeakPtr;
    typedef std::weak_ptr<const ModelArray> ConstModelArrayWeakPtr;
}
