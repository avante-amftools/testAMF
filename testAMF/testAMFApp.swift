//
//  testAMFApp.swift
//  testAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

import SwiftUI

@main
struct testAMFApp: App {
    var body: some Scene {
        DocumentGroup(newDocument: { testAMFDocument() }) { file in
            ContentView(document: file.document)
        }
    }
}

