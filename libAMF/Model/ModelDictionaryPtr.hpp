//
//  ModelDictionaryPtr.hpp
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

#pragma once
#include <memory>

namespace AMF {
    class ModelDictionary;
    typedef std::shared_ptr<ModelDictionary> ModelDictionaryPtr;
    typedef std::shared_ptr<const ModelDictionary> ConstModelDictionaryPtr;
}
