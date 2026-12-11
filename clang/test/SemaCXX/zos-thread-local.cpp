// RUN: %clang_cc1 -std=c++11 -triple s390x-ibm-zos -fsyntax-only -verify=zos %s
// RUN: %clang_cc1 -std=c++11 -triple x86_64-unknown-linux-gnu -fsyntax-only -verify=linux %s

// z/OS supports thread-local storage, but not dynamic initialization or
// destruction of thread-local variables. On z/OS 'thread_local' behaves like
// '__thread', so it has the same restrictions and the note suggesting
// 'thread_local' is not emitted.

int f();
struct NonTrivial { ~NonTrivial(); };

// Constant initialization is always fine.
thread_local int ok = 42;
__thread int ok2 = 42;

// Dynamic initialization.
thread_local int dyn = f(); // zos-error {{initializer for thread-local variable must be a constant expression}}
__thread int dyn2 = f();    // zos-error {{initializer for thread-local variable must be a constant expression}} \
                            // linux-error {{initializer for thread-local variable must be a constant expression}} \
                            // linux-note {{use 'thread_local' to allow this}}

// Non-trivial destruction.
thread_local NonTrivial nt; // zos-error {{type of thread-local variable has non-trivial destruction}}
__thread NonTrivial nt2;    // zos-error {{type of thread-local variable has non-trivial destruction}} \
                            // linux-error {{type of thread-local variable has non-trivial destruction}} \
                            // linux-note {{use 'thread_local' to allow this}}
