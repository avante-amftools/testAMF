//
//  ContentView.swift
//  testAMF
//
//  Created by Ron Aldrich on 11/23/26.
//

import SwiftUI

struct ContentView: View {
    @Binding var document: testAMFDocument

    var body: some View {
        TextEditor(text: $document.text)
    }
}

#Preview {
    ContentView(document: .constant(testAMFDocument()))
}
