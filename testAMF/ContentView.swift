//
//  ContentView.swift
//  testAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

import SwiftUI

struct ContentView: View {
    let document: testAMFDocument
    @State private var rootNode: SWModelNode
    
    init(document: testAMFDocument) {
        self.document = document
        _rootNode = State(initialValue: SWModelNode.attachRoot(document.rootPtr))
    }
    
    var body: some View {
        Form {
            TextField("Name", text: Binding(
                get: { rootNode.name },
                set: { rootNode.setName($0) }
            ))
            
            LabeledContent("Metadata Count", value: "\(rootNode.metadatas.count)")
        }
        .padding()
        .frame(minWidth: 350, minHeight: 200)
    }
}
