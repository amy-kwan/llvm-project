// RUN: %clang_cc1 -std=c++11 -triple s390x-ibm-zos -emit-llvm -o - %s | FileCheck %s --implicit-check-not=_ZTW --implicit-check-not=_ZGV --implicit-check-not=__cxa_thread_atexit --implicit-check-not=__pt_atexit_np

// z/OS does not support dynamic initialization or destruction of thread-local
// variables. 'thread_local' is treated like '__thread': constant-initialized
// variables are plain thread-local globals, and no TLS wrapper functions, init
// guards or destructor registration calls are generated.

// CHECK-DAG: @a = {{.*}}thread_local global i32 42
// CHECK-DAG: @b = {{.*}}thread_local global i32 0
// CHECK-DAG: @c = {{.*}}thread_local global i32 1
thread_local int a = 42;
thread_local int b;
__thread int c = 1;

// Accessing a thread_local variable is a direct reference to the global,
// without going through a TLS wrapper function.
// CHECK-LABEL: define {{.*}}@_Z3getv(
// CHECK: call {{.*}}@llvm.threadlocal.address.p0(ptr {{.*}}@a)
// CHECK: call {{.*}}@llvm.threadlocal.address.p0(ptr {{.*}}@b)
int get() { return a + b; }
