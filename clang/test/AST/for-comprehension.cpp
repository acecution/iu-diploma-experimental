// RUN: %clang_cc1 -std=c++23 -fexperimental-for-comprehensions -verify %s
// RUN: not %clang_cc1 -std=c++23 -fexperimental-for-comprehensions -frecovery-ast -ast-dump %s | FileCheck %s
// RUN: %clang_cc1 -std=c++23 -verify=off -DDISABLED %s
// RUN: %clang_cc1 -std=c++20 -fexperimental-for-comprehensions -verify=off -DDISABLED %s

#ifdef DISABLED
int disabled = for {}; // off-error {{expected expression}}
#else
void test() {
  int result = for {}; // expected-error {{expected a generator in for-comprehension}}
  // CHECK: VarDecl {{.*}} result 'int'
  // CHECK-NEXT: {{.*}}RecoveryExpr {{.*}}<col:16, col:21>

  for { x <- f([] { return 1; }); yield x }; // expected-error {{for-comprehension bodies are not implemented yet}}
  // CHECK-NEXT: {{.*}}RecoveryExpr {{.*}}contains-errors

  for (int i = 0; i < 1; ++i) {}
  // CHECK-NEXT: {{.*}}ForStmt
  int after = 42;
  // CHECK: VarDecl {{.*}} after 'int'
}
#endif
