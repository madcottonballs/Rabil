; ModuleID = 'rabil'
source_filename = "rabil"
target triple = "x86_64-pc-windows-msvc"

define ptr @concat(ptr %str1, ptr %str2) {
entry:
  %str11 = alloca ptr, align 8
  store ptr %str1, ptr %str11, align 8
  %str22 = alloca ptr, align 8
  store ptr %str2, ptr %str22, align 8
  %str13 = load ptr, ptr %str11, align 8
  %calltmp = call i32 @strLength(ptr %str13)
  %str1Length = alloca i32, align 4
  store i32 %calltmp, ptr %str1Length, align 4
  %str24 = load ptr, ptr %str22, align 8
  %calltmp5 = call i32 @strLength(ptr %str24)
  %str2Length = alloca i32, align 4
  store i32 %calltmp5, ptr %str2Length, align 4
  %str1Length6 = load i32, ptr %str1Length, align 4
  %str2Length7 = load i32, ptr %str2Length, align 4
  %addtmp = add i32 %str1Length6, %str2Length7
  %combinedLength = alloca i32, align 4
  store i32 %addtmp, ptr %combinedLength, align 4
  %combinedLength8 = load i32, ptr %combinedLength, align 4
  %addtmp9 = add i32 %combinedLength8, 1
  %malloc.size = sext i32 %addtmp9 to i64
  %malloc.result = call ptr @malloc(i64 %malloc.size)
  %newString = alloca ptr, align 8
  store ptr %malloc.result, ptr %newString, align 8
  %i = alloca i32, align 4
  store i32 0, ptr %i, align 4
  br label %specifiedLoopBody

specifiedLoopBody:                                ; preds = %specifiedLoopLatch, %entry
  %array.ptr = load ptr, ptr %str11, align 8
  %i10 = load i32, ptr %i, align 4
  %char.ptr = getelementptr inbounds i8, ptr %array.ptr, i32 %i10
  %element = load i8, ptr %char.ptr, align 1
  %i11 = load i32, ptr %i, align 4
  %obj.ptr = load ptr, ptr %newString, align 8
  %byte.ptr = getelementptr inbounds i8, ptr %obj.ptr, i32 %i11
  store i8 %element, ptr %byte.ptr, align 1
  br label %specifiedLoopLatch

specifiedLoopLatch:                               ; preds = %specifiedLoopBody
  %valueOfIterator = load i32, ptr %i, align 4
  %addtmp12 = add i32 %valueOfIterator, 1
  store i32 %addtmp12, ptr %i, align 4
  %str1Length13 = load i32, ptr %str1Length, align 4
  %intLessTmp = icmp slt i32 %addtmp12, %str1Length13
  br i1 %intLessTmp, label %specifiedLoopBody, label %specifiedLoopMerge

specifiedLoopMerge:                               ; preds = %specifiedLoopLatch
  %i2 = alloca i32, align 4
  store i32 0, ptr %i2, align 4
  br label %specifiedLoopBody14

specifiedLoopBody14:                              ; preds = %specifiedLoopLatch15, %specifiedLoopMerge
  %array.ptr17 = load ptr, ptr %str22, align 8
  %i218 = load i32, ptr %i2, align 4
  %char.ptr19 = getelementptr inbounds i8, ptr %array.ptr17, i32 %i218
  %element20 = load i8, ptr %char.ptr19, align 1
  %i221 = load i32, ptr %i2, align 4
  %str1Length22 = load i32, ptr %str1Length, align 4
  %addtmp23 = add i32 %i221, %str1Length22
  %obj.ptr24 = load ptr, ptr %newString, align 8
  %byte.ptr25 = getelementptr inbounds i8, ptr %obj.ptr24, i32 %addtmp23
  store i8 %element20, ptr %byte.ptr25, align 1
  br label %specifiedLoopLatch15

specifiedLoopLatch15:                             ; preds = %specifiedLoopBody14
  %valueOfIterator26 = load i32, ptr %i2, align 4
  %addtmp27 = add i32 %valueOfIterator26, 1
  store i32 %addtmp27, ptr %i2, align 4
  %str2Length28 = load i32, ptr %str2Length, align 4
  %intLessTmp29 = icmp slt i32 %addtmp27, %str2Length28
  br i1 %intLessTmp29, label %specifiedLoopBody14, label %specifiedLoopMerge16

specifiedLoopMerge16:                             ; preds = %specifiedLoopLatch15
  %combinedLength30 = load i32, ptr %combinedLength, align 4
  %obj.ptr31 = load ptr, ptr %newString, align 8
  %byte.ptr32 = getelementptr inbounds i8, ptr %obj.ptr31, i32 %combinedLength30
  store i8 0, ptr %byte.ptr32, align 1
  %newString33 = load ptr, ptr %newString, align 8
  %returnValue = alloca ptr, align 8
  store ptr %newString33, ptr %returnValue, align 8
  %returnValue34 = load ptr, ptr %returnValue, align 8
  ret ptr %returnValue34
}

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

declare ptr @malloc(i64)

define i32 @main() {
entry:
  ret i32 0
}
