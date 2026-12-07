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
        List {
            OutlineGroup(rootNode, children: \.children) { node in
                HStack {
                    Text(node.elementID)
                        .fontWeight(.medium)
                    if !node.title.isEmpty {
                        Text("(\(node.title))")
                            .foregroundStyle(.secondary)
                    }
                    Spacer()
                    if node.isNonConformant {
                        Label("Non-Conformant", systemImage: "exclamationmark.triangle.fill")
                            .foregroundStyle(.orange)
                        Button(role: .destructive) {
                            node.removeFromParent()
                        } label: {
                            Image(systemName: "trash")
                        }
                    }
                }
            }
        }
    }
}
