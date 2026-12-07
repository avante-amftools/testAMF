//
//  ModelArray.hpp
//  testAMF
//
//  Created by Ron Aldrich on 12/5/26.
//

#pragma once

#include "ModelNode.hpp"
#include "ModelArrayPtr.hpp"

#include <vector>
#include <memory>
#include <iterator>
#include <string_view>

namespace AMF {
    class AMF_REF_TYPE ModelArray : public ModelNode {
    private:
        typedef ModelNode super;
        
    public:
        // =====================================================================
        // 1. C++ Type-Based Filtering Iterator (for C++ callers)
        // =====================================================================
        template <typename T>
        class TypedIterator {
        public:
            using BaseIter = std::vector<ModelNodePtr>::const_iterator;
            using iterator_category = std::forward_iterator_tag;
            using value_type        = std::shared_ptr<const T>;
            using difference_type   = std::ptrdiff_t;
            using pointer           = value_type*;
            using reference         = value_type;
            
            TypedIterator(BaseIter current, BaseIter end)
            : current_(current), end_(end) {
                advance_to_valid();
            }
            
            reference operator*() const {
                return std::dynamic_pointer_cast<const T>(*current_);
            }
            
            TypedIterator& operator++() {
                ++current_;
                advance_to_valid();
                return *this;
            }
            
            TypedIterator operator++(int) {
                TypedIterator tmp = *this;
                ++(*this);
                return tmp;
            }
            
            bool operator==(const TypedIterator& other) const { return current_ == other.current_; }
            bool operator!=(const TypedIterator& other) const { return current_ != other.current_; }
            
        private:
            void advance_to_valid() {
                while (current_ != end_ && !std::dynamic_pointer_cast<const T>(*current_)) {
                    ++current_;
                }
            }
            
            BaseIter current_;
            BaseIter end_;
        };
        
        template <typename T>
        class TypedRange {
        public:
            TypedRange(const std::vector<ModelNodePtr>& items) : items_(items) {}
            TypedIterator<T> begin() const { return TypedIterator<T>(items_.begin(), items_.end()); }
            TypedIterator<T> end() const   { return TypedIterator<T>(items_.end(), items_.end()); }
        private:
            const std::vector<ModelNodePtr>& items_;
        };
        
        template <typename T>
        TypedRange<T> itemsOfType() const {
            return TypedRange<T>(items_);
        }
        
        // ToDo: Add itemOfType for dictionary style lookup.  Multiple entries of the searched type should signal a warning.
        
        // Question: itemsMatching uses a different code structure than itemsOfType, why is this?
        
        // =====================================================================
        // 2. Schema classID Filtering Iterator (Swift-friendly & runtime-safe)
        // =====================================================================
        class ClassIDIterator {
        public:
            using BaseIter = std::vector<ModelNodePtr>::const_iterator;
            using iterator_category = std::forward_iterator_tag;
            using value_type        = ConstModelNodePtr;
            using difference_type   = std::ptrdiff_t;
            using pointer           = value_type*;
            using reference         = value_type;
            
            ClassIDIterator(BaseIter current, BaseIter end, std::string_view targetClassID)
            : current_(current), end_(end), targetClassID_(targetClassID) {
                advance_to_valid();
            }
            
            reference operator*() const { return *current_; }
            
            ClassIDIterator& operator++() {
                ++current_;
                advance_to_valid();
                return *this;
            }
            
            ClassIDIterator operator++(int) {
                ClassIDIterator tmp = *this;
                ++(*this);
                return tmp;
            }
            
            bool operator==(const ClassIDIterator& other) const { return current_ == other.current_; }
            bool operator!=(const ClassIDIterator& other) const { return current_ != other.current_; }
            
        private:
            // Matches exact classID OR any subtype (e.g. "ns:metadata" matches "ns:metadata:sub")
            bool matches(const ModelNodePtr& node) const {
                if (!node) return false;
                std::string_view id = node->classID();
                if (id == targetClassID_) return true;
                
                // Ensure prefix ends at a ':' delimiter so "ns:meta" doesn't falsely match "ns:metadata"
                return id.size() > targetClassID_.size() &&
                id.starts_with(targetClassID_) &&
                id[targetClassID_.size()] == ':';
            }
            
            void advance_to_valid() {
                while (current_ != end_ && !matches(*current_)) {
                    ++current_;
                }
            }
            
            BaseIter current_;
            BaseIter end_;
            std::string_view targetClassID_;
        };
        
        class ClassIDRange {
        public:
            ClassIDRange(const std::vector<ModelNodePtr>& items, std::string_view targetClassID)
            : items_(items), targetClassID_(targetClassID) {}
            
            ClassIDIterator begin() const { return ClassIDIterator(items_.begin(), items_.end(), targetClassID_); }
            ClassIDIterator end() const   { return ClassIDIterator(items_.end(), items_.end(), targetClassID_); }
        private:
            const std::vector<ModelNodePtr>& items_;
            std::string_view targetClassID_;
        };
        
        ClassIDRange findItemsMatching(std::string_view classIDPrefix) const {
            return ClassIDRange(items_, classIDPrefix);
        }
        
        // ToDo: Add findItemMatching for dictionary style lookup.  Multiple entries of the searched type should signal a warning.
        
        // ToDo: Add findOrCreateItemMatching for dictionay style lookup with automatic creation.

        // --- Existing Methods ---
        static ConstModelArrayPtr cast(const ConstModelNodePtr& node) {
            return std::dynamic_pointer_cast<const ModelArray>(node);
        }
        
        static ModelArrayPtr cast(const ModelNodePtr& node) {
            return std::dynamic_pointer_cast<ModelArray>(node);
        }
        
        size_t count() const { return items_.size(); }
        
        ConstModelNodePtr constAt(size_t index) const { return items_.at(index); }
        ModelNodePtr at(size_t index) { return items_.at(index); }
        
        void append(const ModelNodePtr& item) {
            if (!item) return;
            
            // Detach from any previous parent first
            if (auto oldParent = item->parent()) {
                if (auto oldArray = ModelArray::cast(oldParent)) {
                    oldArray->remove(item);
                }
            }
            
            items_.push_back(item);
            item->setParent(selfPtr());
            notifyChanged();
        }
        
        bool remove(const ModelNodePtr& item) {
            if (!item) return false;
            
            auto it = std::find(items_.begin(), items_.end(), item);
            if (it == items_.end()) return false;
            
            items_.erase(it);
            item->setParent(nullptr);
            notifyChanged();
            return true;
        }

    public:
        ModelArray(const std::string_view classID)
        : super(classID) { }
        
    private:
        std::vector<ModelNodePtr> items_;
    };
}
