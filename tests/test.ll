; ModuleID = 'rabil'
source_filename = "rabil"
target triple = "x86_64-pc-windows-msvc"

@format = private unnamed_addr constant [4 x i8] c"%p\0A\00", align 1

define i32 @main() {
entry:
  %foo = alloca i32, align 4
  store i32 10, ptr %foo, align 4
  %y = alloca ptr, align 8
  store ptr %foo, ptr %y, align 8
  %derefValue = load ptr, ptr %y, align 8
  %printresult = call i32 (ptr, ...) @printf(ptr @format, ptr %derefValue)
  ret i32 0
}

declare i32 @printf(ptr, ...)
