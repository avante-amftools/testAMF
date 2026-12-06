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
    public let id: UInt
    public let namespaceID: String
    public let typeID: String
    
    public var name: String = ""
    public var value: String = ""
    public var children: [SWModelNode] = []
    public var metadatas: [SWModelNode] = []
    
    private let cppNode: AMF.ModelNodePtr
    private static var cache = NSMapTable<NSNumber, SWModelNode>.strongToWeakObjects()
    
    public static func resolve(_ cppNode: AMF.ModelNodePtr) -> SWModelNode {
        let ref = cppNode.pointee
        let key = NSNumber(value: ref.address())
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
    
    private init(cppNode: AMF.ModelNodePtr) {
        self.cppNode = cppNode
        let ref = cppNode.pointee
        self.id = ref.address()
        self.namespaceID = String(ref.namespaceID())
        self.typeID = String(ref.typeID())
        sync()
    }
    
    public var parent: SWModelNode? {
        let parentPtr: AMF.ModelNodePtr = cppNode.pointee.parent()
        guard parentPtr.__convertToBool() else { return nil }
        return SWModelNode.resolve(parentPtr)
    }
    
    public func setName(_ newName: String) {
        guard self.name != newName else { return }
        cppNode.pointee.setName(std.string(newName))
        sync()
    }
    
    public func setValue(_ newValue: String) {
        guard self.value != newValue else { return }
        cppNode.pointee.setValue(std.string(newValue))
        sync()
        parent?.sync()
    }
    
    public func sync() {
        let ref = cppNode.pointee
        
        let latestName = String(ref.name())
        if self.name != latestName { self.name = latestName }
        
        let latestValue = String(ref.value())
        if self.value != latestValue { self.value = latestValue }
        
        let count = ref.childCount()
        var updatedChildren: [SWModelNode] = []
        updatedChildren.reserveCapacity(count)
        for i in 0..<count {
            updatedChildren.append(SWModelNode.resolve(ref.childAt(i)))
        }
        self.children = updatedChildren
        
        let cppMetadatas = ref.metadatas()
        var updatedMetadatas: [SWModelNode] = []
        updatedMetadatas.reserveCapacity(cppMetadatas.size())
        for i in 0..<cppMetadatas.size() {
            updatedMetadatas.append(SWModelNode.resolve(AMF.ModelMetadata.toNode(cppMetadatas[i])))
        }
        self.metadatas = updatedMetadatas
    }
}
