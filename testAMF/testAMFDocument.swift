//
//  testAMFDocument.swift
//  testAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

import SwiftUI
import UniformTypeIdentifiers

extension UTType {
    static var amfDocument: UTType {
        UTType(importedAs: "org.astm.amf", conformingTo: .xml)
    }
}

final class testAMFDocument: ReferenceFileDocument {
    typealias Snapshot = Data
    
    static var readableContentTypes: [UTType] { [.amfDocument, .xml] }
    
    let rootPtr: AMF.ModelRootPtr
    let rootNode: SWModelNode
    
    init() {
        let root = AMF.ModelRoot.create()
        self.rootPtr = root
        self.rootNode = MainActor.assumeIsolated {
            SWModelNode.attachRoot(root)
        }
    }

    required init(configuration: ReadConfiguration) throws {
        // Placeholder until AMFReader is wired up
        let root = AMF.ModelRoot.create()
        self.rootPtr = root
        self.rootNode = MainActor.assumeIsolated {
            SWModelNode.attachRoot(root)
        }
    }
    
    func snapshot(contentType: UTType) throws -> Data {
        // Placeholder until XML serializer is wired up
        return Data()
    }
    
    func fileWrapper(snapshot: Data, configuration: WriteConfiguration) throws -> FileWrapper {
        return FileWrapper(regularFileWithContents: snapshot)
    }
}
