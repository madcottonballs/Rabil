; ModuleID = 'rabil'
source_filename = "rabil"
target triple = "x86_64-pc-windows-msvc"

@input.linebreaks = private unnamed_addr constant [3 x i8] c"\0D\0A\00", align 1
@booltrue = private unnamed_addr constant [5 x i8] c"true\00", align 1
@boolfalse = private unnamed_addr constant [6 x i8] c"false\00", align 1
@format = private unnamed_addr constant [4 x i8] c"%s\0A\00", align 1

define i32 @strLength(ptr %definition) {
entry:
  %definition1 = alloca ptr, align 8
  store ptr %definition, ptr %definition1, align 8
  %i = alloca i32, align 4
  store i32 0, ptr %i, align 4
  br label %whileConditional

whileConditional:                                 ; preds = %whileBody, %entry
  %array.ptr = load ptr, ptr %definition1, align 8
  %i2 = load i32, ptr %i, align 4
  %char.ptr = getelementptr inbounds i8, ptr %array.ptr, i32 %i2
  %element = load i8, ptr %char.ptr, align 1
  %intInEqualityTmp = icmp ne i8 %element, 0
  br i1 %intInEqualityTmp, label %whileBody, label %whileMerge

whileBody:                                        ; preds = %whileConditional
  %tempValOfVar = load i32, ptr %i, align 4
  %comaddtmp = add i32 %tempValOfVar, 1
  store i32 %comaddtmp, ptr %i, align 4
  br label %whileConditional

whileMerge:                                       ; preds = %whileConditional
  %i3 = load i32, ptr %i, align 4
  ret i32 %i3
}

define i1 @strComp(ptr %str1, ptr %str2) {
entry:
  %str11 = alloca ptr, align 8
  store ptr %str1, ptr %str11, align 8
  %str22 = alloca ptr, align 8
  store ptr %str2, ptr %str22, align 8
  %str13 = load ptr, ptr %str11, align 8
  %calltmp = call i32 @strLength(ptr %str13)
  %lengthOfStr1 = alloca i32, align 4
  store i32 %calltmp, ptr %lengthOfStr1, align 4
  %lengthOfStr14 = load i32, ptr %lengthOfStr1, align 4
  %str25 = load ptr, ptr %str22, align 8
  %calltmp6 = call i32 @strLength(ptr %str25)
  %intInEqualityTmp = icmp ne i32 %lengthOfStr14, %calltmp6
  br i1 %intInEqualityTmp, label %then, label %merge

then:                                             ; preds = %entry
  ret i1 false

merge:                                            ; preds = %entry
  %i = alloca i32, align 4
  store i32 0, ptr %i, align 4
  br label %specifiedLoopBody

specifiedLoopBody:                                ; preds = %specifiedLoopLatch, %merge
  %array.ptr = load ptr, ptr %str11, align 8
  %i7 = load i32, ptr %i, align 4
  %char.ptr = getelementptr inbounds i8, ptr %array.ptr, i32 %i7
  %element = load i8, ptr %char.ptr, align 1
  %array.ptr8 = load ptr, ptr %str22, align 8
  %i9 = load i32, ptr %i, align 4
  %char.ptr10 = getelementptr inbounds i8, ptr %array.ptr8, i32 %i9
  %element11 = load i8, ptr %char.ptr10, align 1
  %intInEqualityTmp12 = icmp ne i8 %element, %element11
  br i1 %intInEqualityTmp12, label %then13, label %merge14

specifiedLoopLatch:                               ; preds = %merge14
  %valueOfIterator = load i32, ptr %i, align 4
  %addtmp = add i32 %valueOfIterator, 1
  store i32 %addtmp, ptr %i, align 4
  %lengthOfStr115 = load i32, ptr %lengthOfStr1, align 4
  %intLessTmp = icmp slt i32 %addtmp, %lengthOfStr115
  br i1 %intLessTmp, label %specifiedLoopBody, label %specifiedLoopMerge

specifiedLoopMerge:                               ; preds = %specifiedLoopLatch
  ret i1 true

then13:                                           ; preds = %specifiedLoopBody
  ret i1 false

merge14:                                          ; preds = %specifiedLoopBody
  br label %specifiedLoopLatch
}

define i32 @main() {
entry:
  %string.storage = alloca [2 x i8], align 1
  %string.ptr = getelementptr inbounds [2 x i8], ptr %string.storage, i32 0, i32 0
  %string.char.ptr = getelementptr inbounds i8, ptr %string.ptr, i32 0
  store i8 110, ptr %string.char.ptr, align 1
  %string.char.ptr1 = getelementptr inbounds i8, ptr %string.ptr, i32 1
  store i8 0, ptr %string.char.ptr1, align 1
  %userInput = alloca ptr, align 8
  store ptr %string.char.ptr, ptr %userInput, align 8
  br label %unCondLoopBody

unCondLoopBody:                                   ; preds = %merge, %entry
  %input.storage = alloca [256 x i8], align 1
  %input.buffer = getelementptr inbounds [256 x i8], ptr %input.storage, i32 0, i32 0
  store i8 0, ptr %input.buffer, align 1
  %stdin = call ptr @__acrt_iob_func(i32 0)
  %input.result = call ptr @fgets(ptr %input.buffer, i32 256, ptr %stdin)
  %input.length = call i64 @strcspn(ptr %input.buffer, ptr @input.linebreaks)
  %input.terminator = getelementptr inbounds i8, ptr %input.buffer, i64 %input.length
  store i8 0, ptr %input.terminator, align 1
  store ptr %input.buffer, ptr %userInput, align 8
  %userInput2 = load ptr, ptr %userInput, align 8
  %string.storage3 = alloca [4 x i8], align 1
  %string.ptr4 = getelementptr inbounds [4 x i8], ptr %string.storage3, i32 0, i32 0
  %string.char.ptr5 = getelementptr inbounds i8, ptr %string.ptr4, i32 0
  store i8 99, ptr %string.char.ptr5, align 1
  %string.char.ptr6 = getelementptr inbounds i8, ptr %string.ptr4, i32 1
  store i8 108, ptr %string.char.ptr6, align 1
  %string.char.ptr7 = getelementptr inbounds i8, ptr %string.ptr4, i32 2
  store i8 115, ptr %string.char.ptr7, align 1
  %string.char.ptr8 = getelementptr inbounds i8, ptr %string.ptr4, i32 3
  store i8 0, ptr %string.char.ptr8, align 1
  %calltmp = call i1 @strComp(ptr %userInput2, ptr %string.char.ptr5)
  br i1 %calltmp, label %then, label %merge

unCondLoopMerge:                                  ; preds = %then
  ret i32 0

then:                                             ; preds = %unCondLoopBody
  br label %unCondLoopMerge

merge:                                            ; preds = %unCondLoopBody
  %userInput9 = load ptr, ptr %userInput, align 8
  %string.storage10 = alloca [6 x i8], align 1
  %string.ptr11 = getelementptr inbounds [6 x i8], ptr %string.storage10, i32 0, i32 0
  %string.char.ptr12 = getelementptr inbounds i8, ptr %string.ptr11, i32 0
  store i8 104, ptr %string.char.ptr12, align 1
  %string.char.ptr13 = getelementptr inbounds i8, ptr %string.ptr11, i32 1
  store i8 101, ptr %string.char.ptr13, align 1
  %string.char.ptr14 = getelementptr inbounds i8, ptr %string.ptr11, i32 2
  store i8 108, ptr %string.char.ptr14, align 1
  %string.char.ptr15 = getelementptr inbounds i8, ptr %string.ptr11, i32 3
  store i8 108, ptr %string.char.ptr15, align 1
  %string.char.ptr16 = getelementptr inbounds i8, ptr %string.ptr11, i32 4
  store i8 111, ptr %string.char.ptr16, align 1
  %string.char.ptr17 = getelementptr inbounds i8, ptr %string.ptr11, i32 5
  store i8 0, ptr %string.char.ptr17, align 1
  %calltmp18 = call i1 @strComp(ptr %userInput9, ptr %string.char.ptr12)
  %booltext = select i1 %calltmp18, ptr @booltrue, ptr @boolfalse
  %printresult = call i32 (ptr, ...) @printf(ptr @format, ptr %booltext)
  br label %unCondLoopBody
}

declare ptr @fgets(ptr, i32, ptr)

declare ptr @__acrt_iob_func(i32)

declare i64 @strcspn(ptr, ptr)

declare i32 @printf(ptr, ...)
