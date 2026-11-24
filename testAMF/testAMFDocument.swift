//
//  testAMFDocument.swift
//  testAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

import SwiftUI
import UniformTypeIdentifiers
import CxxStdlib

struct testAMFDocument: FileDocument, @unchecked Sendable {
    static var readableContentTypes: [UTType] { [.plainText] }
    
    let rootPtr: AMF.ModelRootPtr
    
    init() {
        self.rootPtr = AMF.ModelRoot.create(std.string("millimeter"), std.string("1.2"))
    }
    
    init(configuration: ReadConfiguration) throws {
        self.rootPtr = AMF.ModelRoot.create(std.string("millimeter"), std.string("1.2"))
    }
    
    func fileWrapper(configuration: WriteConfiguration) throws -> FileWrapper {
        return FileWrapper(regularFileWithContents: Data())
    }
}
