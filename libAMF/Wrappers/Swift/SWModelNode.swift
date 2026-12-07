//
//  SWModelNode.swift
//  libAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

import Observation
import Foundation
import CxxStdlib

@Observable
@MainActor
public final class SWModelNode: Identifiable {
    // MARK: - Immutable Schema & Instance Identity
    public let id: UInt
    public let classID: String
    public let namespaceID: String
    public let typeID: String
    public let subtypeID: String
    public let elementID: String
    public let isNonConformant: Bool
    
    // MARK: - Observable UI State
    public var title: String = ""
    public var value: String = ""
    public var rawInnerXML: String = ""
    
    /// `nil` for leaf nodes (e.g. ModelMetadata, ModelUnknown);
    /// `[SWModelNode]` (possibly empty) for container nodes (`ModelArray` / `ModelRoot`).
    public var children: [SWModelNode]? = nil
    
    /// Formatted label for outline views: `elementID` or `elementID (title)`.
    public var outlineLabel: String {
        title.isEmpty ? elementID : "\(elementID) (\(title))"
    }
    
    // MARK: - C++ Backing & Instance Cache
    private let cppNode: AMF.ModelNodePtr
    private static var cache = NSMapTable<NSNumber, SWModelNode>.strongToWeakObjects()
    
    public static func resolve(_ cppNode: AMF.ModelNodePtr) -> SWModelNode {
        let address = cppNode.pointee.address()
        let key = NSNumber(value: address)
        if let existing = cache.object(forKey: key) {
            return existing
        }
        
        let node = SWModelNode(cppNode: cppNode)
        cache.setObject(node, forKey: key)
        return node
    }
    
    public static func attachRoot(_ rootPtr: AMF.ModelRootPtr) -> SWModelNode {
        let nodePtr = AMF.ModelRoot.asModelNode(rootPtr)
        nodePtr.pointee.setRawChangeCallback(nil) { _, changedCppNode in
            guard let changedCppNode else { return }
            let address = changedCppNode.address()
            Task { @MainActor in
                SWModelNode.handleCppChange(address: address)
            }
        }
        return resolve(nodePtr)
    }
    
    private static func handleCppChange(address: UInt) {
        let key = NSNumber(value: address)
        if let wrapper = cache.object(forKey: key) {
            wrapper.sync()
            wrapper.parent?.sync()
        }
    }
    
    // MARK: - Initialization
    private init(cppNode: AMF.ModelNodePtr) {
        self.cppNode = cppNode
        let ref = cppNode.pointee
        
        self.id = ref.address()
        self.classID = String(ref.classID())
        self.namespaceID = String(ref.namespaceID())
        self.typeID = String(ref.typeID())
        self.subtypeID = String(ref.subtypeID())
        self.elementID = String(ref.elementID())
        
        let unknownPtr = AMF.ModelUnknown.cast(cppNode)
        self.isNonConformant = unknownPtr.__convertToBool()
        
        sync()
    }
    
    // MARK: - Hierarchy & Grouping Queries
    public var parent: SWModelNode? {
        let parentPtr: AMF.ModelNodePtr = cppNode.pointee.parent()
        guard parentPtr.__convertToBool() else { return nil }
        return SWModelNode.resolve(parentPtr)
    }
    
    /// Filters child items by classID prefix (e.g., `"<amf>"` or `"custom:metadata"`).
    public func items(matching classIDPrefix: String) -> [SWModelNode] {
        guard let children else { return [] }
        return children.filter { child in
            if child.classID == classIDPrefix { return true }
            return child.classID.hasPrefix(classIDPrefix + ":")
        }
    }
    
    /// Groups direct children by their `namespaceID` for inspector/outline UI sections.
    public var childrenGroupedByNamespace: [(namespaceID: String, items: [SWModelNode])] {
        guard let children else { return [] }
        var order: [String] = []
        var buckets: [String: [SWModelNode]] = [:]
        
        for child in children {
            if buckets[child.namespaceID] == nil {
                order.append(child.namespaceID)
                buckets[child.namespaceID] = []
            }
            buckets[child.namespaceID]?.append(child)
        }
        
        return order.map { (namespaceID: $0, items: buckets[$0] ?? []) }
    }
    
    // MARK: - Mutations
    public func setValue(_ newValue: String) {
        guard self.value != newValue else { return }
        cppNode.pointee.setValue(std.string(newValue))
        sync()
        parent?.sync()
    }
    
    /// Removes this node from its parent `ModelArray` (used for deleting non-conformant nodes or items).
    @discardableResult
    public func removeFromParent() -> Bool {
        let parentPtr: AMF.ModelNodePtr = cppNode.pointee.parent()
        guard parentPtr.__convertToBool() else { return false }
        
        let parentArrayPtr = AMF.ModelArray.cast(parentPtr)
        guard parentArrayPtr.__convertToBool() else { return false }
        
        let removed = parentArrayPtr.pointee.remove(cppNode)
        if removed {
            parent?.sync()
        }
        return removed
    }
    
    // MARK: - C++ -> Swift State Synchronization
    public func sync() {
        let ref = cppNode.pointee
        
        let latestTitle = String(ref.title())
        if self.title != latestTitle {
            self.title = latestTitle
        }
        
        let latestValue = String(ref.value())
        if self.value != latestValue {
            self.value = latestValue
        }
        
        let unknownPtr = AMF.ModelUnknown.cast(cppNode)
        if unknownPtr.__convertToBool() {
            let latestRawXML = String(unknownPtr.pointee.rawInnerXML())
            if self.rawInnerXML != latestRawXML {
                self.rawInnerXML = latestRawXML
            }
        }
        
        // Project ModelArray items into `children` (nil for non-array leaf nodes)
        let arrayPtr = AMF.ModelArray.cast(cppNode)
        if arrayPtr.__convertToBool() {
            let count = arrayPtr.pointee.count()
            var updatedChildren: [SWModelNode] = []
            updatedChildren.reserveCapacity(count)
            
            for i in 0..<count {
                let childPtr: AMF.ModelNodePtr = arrayPtr.pointee.at(i)
                updatedChildren.append(SWModelNode.resolve(childPtr))
            }
            
            if self.children?.map(\.id) != updatedChildren.map(\.id) {
                self.children = updatedChildren
            }
        } else if self.children != nil {
            self.children = nil
        }
    }
}
