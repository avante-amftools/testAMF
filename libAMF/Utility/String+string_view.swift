//
//  String+string_view.swift
//  testAMF
//
//  Created by Ron Aldrich on 12/6/26.
//

import Foundation
import CxxStdlib

extension String {
    public init(_ view: std.string_view) {
        self = String(AMF.StringHelper.toString(view))
    }
}
