// RUN: %clang_cc1 -triple s390x-ibm-zos -emit-llvm -o - %s | FileCheck %s

// 64-bit z/OS supports thread-local storage.

// CHECK-DAG: @a = {{.*}}thread_local global i32 42
// CHECK-DAG: @b = {{.*}}thread_local global i32 0
// CHECK-DAG: @c = {{.*}}thread_local global i32 7
// CHECK-DAG: @d = external {{.*}}thread_local global i32
__thread int a = 42;
__thread int b;
_Thread_local int c = 7;
extern __thread int d;

int get(void) { return a + b + c + d; }
