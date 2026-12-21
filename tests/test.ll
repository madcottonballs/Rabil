; ModuleID = 'rabil'
source_filename = "rabil"
target triple = "x86_64-pc-windows-msvc"

@format = private unnamed_addr constant [6 x i8] c"%hhd\0A\00", align 1

define i32 @main() {
entry:
  %largeNumber = alloca i32, align 4
  store i32 1410065408, ptr %largeNumber, align 4
  %largeNumber1 = load i32, ptr %largeNumber, align 4
  %malloc.size = sext i32 %largeNumber1 to i64
  %malloc.result = call ptr @malloc(i64 %malloc.size)
  %foo = alloca ptr, align 8
  store ptr %malloc.result, ptr %foo, align 8
  %i = alloca i32, align 4
  store i32 0, ptr %i, align 4
  br label %specifiedLoopBody

specifiedLoopBody:                                ; preds = %specifiedLoopLatch, %entry
  %array.ptr = load ptr, ptr %foo, align 8
  %i2 = load i32, ptr %i, align 4
  %element.ptr = getelementptr inbounds i8, ptr %array.ptr, i32 %i2
  %element = load i8, ptr %element.ptr, align 1
  %printresult = call i32 (ptr, ...) @printf(ptr @format, i8 %element)
  br label %specifiedLoopLatch

specifiedLoopLatch:                               ; preds = %specifiedLoopBody
  %valueOfIterator = load i32, ptr %i, align 4
  %addtmp = add i32 %valueOfIterator, 1
  store i32 %addtmp, ptr %i, align 4
  %largeNumber3 = load i32, ptr %largeNumber, align 4
  %intLessTmp = icmp slt i32 %addtmp, %largeNumber3
  br i1 %intLessTmp, label %specifiedLoopBody, label %specifiedLoopMerge

specifiedLoopMerge:                               ; preds = %specifiedLoopLatch
  ret i32 0
}

declare ptr @malloc(i64)

declare i32 @printf(ptr, ...)
