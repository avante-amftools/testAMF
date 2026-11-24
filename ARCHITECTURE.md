# libAMF & SwiftUI Architecture

## Overview

`libAMF` is a self-sufficient, cross-platform C++ data model for Additive Manufacturing File Format (AMF) documents, designed to integrate cleanly with SwiftUI's `@Observable` reactive architecture (as well as future language bindings).

## Core Architectural Principles

1. **C++ as Sole Owner & Factory:**
    - The C++ library constructs, owns, and mutates all model objects internally via `std::shared_ptr`.
    - UI layers never allocate C++ model nodes directly; they invoke C++ factory methods (e.g., `AMF::ModelRoot::create(...)`).
2. **Single Unified UI Wrapper (`SWModelNode`):**
    - Rather than creating a 1:1 Swift wrapper class for every C++ subclass, SwiftUI interacts exclusively with a single `@Observable @MainActor` class: `SWModelNode`.
    - Future language bindings will follow the same `<LANG>ModelNode` naming convention (e.g., `PYModelNode`, `JSModelNode`).
3. **Attributes as Default-Namespace Metadata:**
    - Because XML attribute names (`unit`, `version`, `id`, etc.) and `<metadata type="...">` identifiers do not collide in the AMF specification, node attributes are stored as `ModelMetadata` children in the default namespace (`kDefaultNamespaceID = ""`).
    - This eliminates separate attribute dictionaries and unifies property editing across the UI.
4. **Decoupled Serialization Formatting:**
    - In-memory nodes store immutable `(namespaceID, typeID)` pairs and never cache formatted XML tag strings (such as `namespaceID:typeID` vs. `typeID`). Formatting rules belong exclusively to the serializer/deserializer.

## C++ Module Design (`namespace AMF`)

### Header Organization

    - Every class is declared in its own header (`ModelNode.hpp`, `ModelMetadata.hpp`, `ModelRoot.hpp`).
    - Shared pointer typedefs live in dedicated `{ClassName}Ptr.hpp` headers containing forward declarations to eliminate circular `#include` dependencies:
    - `ModelNodePtr.hpp` -> `ModelNodePtr`, `ConstModelNodePtr`, `ModelNodeWeakPtr`, `ConstModelNodeWeakPtr`
    - `ModelMetadataPtr.hpp` -> `ModelMetadataPtr`, `ConstModelMetadataPtr`
    - `ModelRootPtr.hpp` -> `ModelRootPtr`, `ConstModelRootPtr`

### Class Hierarchy & Responsibilities

    | Class | Role |
    | :--- | :--- |
    | **`ModelNode`** | Base class for all nodes. Holds immutable `namespaceID_` and `typeID_`, mutable `value_`, `parent_` (`ModelNodeWeakPtr`), `children_`, `metadatas_`, and change notification bubbling. |
    | **`ModelRoot`** | Document root (`namespaceID = ""`, `typeID = "amf"`). Stores document-level attributes (`unit`, `version`) as default-namespace `ModelMetadata` children. |
    | **`ModelMetadata`** | Represents both AMF `<metadata>` tags and element attributes. Uses `typeID` to denote metadata usage/attribute name and `value_` for content. |
    | **`ModelArray`** *(Planned)* | Specialized container for organizing repeated metadata elements. |
    | **`ModelDictionary`** *(Planned)* | Keyed container indexed on `(namespaceID, typeID)` tuples. |

### Object Lifecycle & Graph Assembly

    1. **Construct:** Instantiate via `ModelNode::createInstance<T>(namespaceID, typeID)` with immutable schema identity. `createInstance` binds `self_` (`ModelNodeWeakPtr`) upon creation (replacing `std::enable_shared_from_this` for clean Swift C++ interop).
    2. **Attach:** Call `child->setParent(parent)`. `setParent` is the single source of truth for tree relationships—automatically detaching from any previous parent (`removeChild`), updating `parent_`, and attaching to the new parent (`addChild`).
    3. **Mutate:** Populate mutable state (`setValue`, `setMetadataValue`, `setName`). Because the node is already attached to its parent, mutations bubble immediately to observers.

### Swift C++ Interop Conventions

    - C++ classes are annotated with `AMF_REF_TYPE` (`SWIFT_IMMORTAL_REFERENCE` when `<swift/bridging>` is available, empty macro on other platforms) so Swift imports them as reference types without copying.
    - Accessors exposed to Swift return values (`std::string`, `ModelNodePtr`, `size_t`) rather than `const` references to satisfy Swift's foreign reference lifetime rules.
    - Static `cast(...)` and `toNode(...)` helpers live on concrete subclasses (`ModelMetadata`, `ModelRoot`) so `ModelNode` has zero knowledge of derived classes.

## Swift Projection Layer (`SWModelNode`)

    - **Instance Identity & Caching:** `SWModelNode` uses `ModelNode::address()` (`uintptr_t`) as its `Identifiable` ID and caches active wrappers in an `NSMapTable<NSNumber, SWModelNode>.strongToWeakObjects()`. Each live C++ `ModelNode` maps to at most one `SWModelNode` instance while referenced by SwiftUI.
    - **Reactive Change Bubbling:**
        1. Any C++ mutation (`setValue`, `addChild`, `removeChild`) calls `notifyChanged(selfPtr())`, which walks `parent_` up the tree invoking registered `ChangeCallback` handlers.
        2. `SWModelNode.attachRoot(_:)` registers a C-compatible `RawChangeCallback` on the root node that dispatches the affected node's `address()` to `@MainActor`.
        3. `SWModelNode.handleCppChange(address:)` looks up the cached wrapper, calls `sync()` (and `parent?.sync()` when metadata changes), and updates `@Observable` properties only when values differ—triggering minimal SwiftUI view invalidation.

## Roadmap

    - [x] Core `ModelNode`, `ModelMetadata`, and `ModelRoot` hierarchy in `namespace AMF`
    - [x] `setParent`-driven graph assembly and cached `metadatas_` tracking
    - [x] Hierarchical change notification bubbling from C++ to `@Observable` `SWModelNode`
    - [x] Minimal SwiftUI `DocumentGroup` test harness editing `ModelRoot` name
    - `ModelArray` and `ModelDictionary` container specialization for metadata
    - Undo/Redo (`UndoManager`) integration and `FileDocument` dirty-state tracking
    - AMF domain element classes (`ModelObject`, `ModelMesh`, `ModelVolume`, `ModelMaterial`, `ModelConstellation`)
    - XML serialization and deserialization (`FileDocument` read/write)
