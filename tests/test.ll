; ModuleID = 'rabil'
source_filename = "rabil"
target triple = "x86_64-pc-windows-msvc"

@format = private unnamed_addr constant [4 x i8] c"%s\0A\00", align 1
@format.1 = private unnamed_addr constant [6 x i8] c"%hhd\0A\00", align 1

define i32 @main() {
entry:
  %string.storage = alloca [6 x i8], align 1
  %string.ptr = getelementptr inbounds [6 x i8], ptr %string.storage, i32 0, i32 0
  %string.char.ptr = getelementptr inbounds i8, ptr %string.ptr, i32 0
  store i8 104, ptr %string.char.ptr, align 1
  %string.char.ptr1 = getelementptr inbounds i8, ptr %string.ptr, i32 1
  store i8 101, ptr %string.char.ptr1, align 1
  %string.char.ptr2 = getelementptr inbounds i8, ptr %string.ptr, i32 2
  store i8 108, ptr %string.char.ptr2, align 1
  %string.char.ptr3 = getelementptr inbounds i8, ptr %string.ptr, i32 3
  store i8 108, ptr %string.char.ptr3, align 1
  %string.char.ptr4 = getelementptr inbounds i8, ptr %string.ptr, i32 4
  store i8 111, ptr %string.char.ptr4, align 1
  %string.char.ptr5 = getelementptr inbounds i8, ptr %string.ptr, i32 5
  store i8 0, ptr %string.char.ptr5, align 1
  %example = alloca ptr, align 8
  store ptr %string.char.ptr, ptr %example, align 8
  %obj.ptr = load ptr, ptr %example, align 8
  %byte.ptr = getelementptr inbounds i8, ptr %obj.ptr, i32 0
  store i8 106, ptr %byte.ptr, align 1
  %example6 = load ptr, ptr %example, align 8
  %printresult = call i32 (ptr, ...) @printf(ptr @format, ptr %example6)
  %array.ptr = load ptr, ptr %example, align 8
  %char.ptr = getelementptr inbounds i8, ptr %array.ptr, i32 0
  %element = load i8, ptr %char.ptr, align 1
  %printresult7 = call i32 (ptr, ...) @printf(ptr @format.1, i8 %element)
  ret i32 0
}

declare i32 @printf(ptr, ...)
