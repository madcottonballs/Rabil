; ModuleID = 'rabil'
source_filename = "rabil"
target triple = "x86_64-pc-windows-msvc"

@format = private unnamed_addr constant [4 x i8] c"%d\0A\00", align 1

define i32 @main() {
entry:
  %i = alloca i32, align 4
  store i32 0, ptr %i, align 4
  br label %iterativeLoopBody

iterativeLoopBody:                                ; preds = %iterativeLoopLatch, %entry
  %i1 = load i32, ptr %i, align 4
  %intEqualityTmp = icmp eq i32 %i1, 3
  br i1 %intEqualityTmp, label %then, label %merge

iterativeLoopLatch:                               ; preds = %merge5, %then
  %valueOfIterator = load i32, ptr %i, align 4
  %addtmp = add i32 %valueOfIterator, 1
  store i32 %addtmp, ptr %i, align 4
  br label %iterativeLoopBody

iterativeLoopMerge:                               ; preds = %then4
  ret i32 0

then:                                             ; preds = %iterativeLoopBody
  br label %iterativeLoopLatch

merge:                                            ; preds = %iterativeLoopBody
  %i2 = load i32, ptr %i, align 4
  %printresult = call i32 (ptr, ...) @printf(ptr @format, i32 %i2)
  %i3 = load i32, ptr %i, align 4
  %intGtrOrEqTmp = icmp sge i32 %i3, 10
  br i1 %intGtrOrEqTmp, label %then4, label %merge5

then4:                                            ; preds = %merge
  br label %iterativeLoopMerge

merge5:                                           ; preds = %merge
  br label %iterativeLoopLatch
}

declare i32 @printf(ptr, ...)
