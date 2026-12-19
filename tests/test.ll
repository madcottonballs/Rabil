; ModuleID = 'rabil'
source_filename = "rabil"
target triple = "x86_64-pc-windows-msvc"

@array.text = private unnamed_addr constant [2 x i8] c"[\00", align 1
@array.format = private unnamed_addr constant [3 x i8] c"%s\00", align 1
@format = private unnamed_addr constant [3 x i8] c"%d\00", align 1
@array.text.1 = private unnamed_addr constant [3 x i8] c", \00", align 1
@array.format.2 = private unnamed_addr constant [3 x i8] c"%s\00", align 1
@format.3 = private unnamed_addr constant [3 x i8] c"%d\00", align 1
@array.text.4 = private unnamed_addr constant [3 x i8] c"]\0A\00", align 1
@array.format.5 = private unnamed_addr constant [3 x i8] c"%s\00", align 1

define i32 @main() {
entry:
  %arraytmp = alloca [2 x i32], align 4
  %var = alloca ptr, align 8
  store ptr %arraytmp, ptr %var, align 8
  %array.ptr = load ptr, ptr %var, align 8
  %element.ptr = getelementptr inbounds [2 x i32], ptr %array.ptr, i32 100, i32 0
  store i32 100, ptr %element.ptr, align 4
  %var1 = load ptr, ptr %var, align 8
  %array.print = call i32 (ptr, ...) @printf(ptr @array.format, ptr @array.text)
  %array.element.ptr = getelementptr inbounds [2 x i32], ptr %var1, i32 0, i32 0
  %array.element = load i32, ptr %array.element.ptr, align 4
  %array.element.print = call i32 (ptr, ...) @printf(ptr @format, i32 %array.element)
  %array.print2 = call i32 (ptr, ...) @printf(ptr @array.format.2, ptr @array.text.1)
  %array.element.ptr3 = getelementptr inbounds [2 x i32], ptr %var1, i32 0, i32 1
  %array.element4 = load i32, ptr %array.element.ptr3, align 4
  %array.element.print5 = call i32 (ptr, ...) @printf(ptr @format.3, i32 %array.element4)
  %array.print6 = call i32 (ptr, ...) @printf(ptr @array.format.5, ptr @array.text.4)
  ret i32 0
}

declare i32 @printf(ptr, ...)
