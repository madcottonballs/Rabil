; ModuleID = 'rabil'
source_filename = "rabil"
target triple = "x86_64-pc-windows-msvc"

define i32 @main() {
entry:
  %string.storage = alloca [12 x i8], align 1
  %string.ptr = getelementptr inbounds [12 x i8], ptr %string.storage, i32 0, i32 0
  %string.char.ptr = getelementptr inbounds i8, ptr %string.ptr, i32 0
  store i8 101, ptr %string.char.ptr, align 1
  %string.char.ptr1 = getelementptr inbounds i8, ptr %string.ptr, i32 1
  store i8 120, ptr %string.char.ptr1, align 1
  %string.char.ptr2 = getelementptr inbounds i8, ptr %string.ptr, i32 2
  store i8 97, ptr %string.char.ptr2, align 1
  %string.char.ptr3 = getelementptr inbounds i8, ptr %string.ptr, i32 3
  store i8 109, ptr %string.char.ptr3, align 1
  %string.char.ptr4 = getelementptr inbounds i8, ptr %string.ptr, i32 4
  store i8 112, ptr %string.char.ptr4, align 1
  %string.char.ptr5 = getelementptr inbounds i8, ptr %string.ptr, i32 5
  store i8 108, ptr %string.char.ptr5, align 1
  %string.char.ptr6 = getelementptr inbounds i8, ptr %string.ptr, i32 6
  store i8 101, ptr %string.char.ptr6, align 1
  %string.char.ptr7 = getelementptr inbounds i8, ptr %string.ptr, i32 7
  store i8 46, ptr %string.char.ptr7, align 1
  %string.char.ptr8 = getelementptr inbounds i8, ptr %string.ptr, i32 8
  store i8 116, ptr %string.char.ptr8, align 1
  %string.char.ptr9 = getelementptr inbounds i8, ptr %string.ptr, i32 9
  store i8 120, ptr %string.char.ptr9, align 1
  %string.char.ptr10 = getelementptr inbounds i8, ptr %string.ptr, i32 10
  store i8 116, ptr %string.char.ptr10, align 1
  %string.char.ptr11 = getelementptr inbounds i8, ptr %string.ptr, i32 11
  store i8 0, ptr %string.char.ptr11, align 1
  %string.storage12 = alloca [2 x i8], align 1
  %string.ptr13 = getelementptr inbounds [2 x i8], ptr %string.storage12, i32 0, i32 0
  %string.char.ptr14 = getelementptr inbounds i8, ptr %string.ptr13, i32 0
  store i8 114, ptr %string.char.ptr14, align 1
  %string.char.ptr15 = getelementptr inbounds i8, ptr %string.ptr13, i32 1
  store i8 0, ptr %string.char.ptr15, align 1

  
  %file = call ptr @fopen(ptr %string.char.ptr, ptr %string.char.ptr14)
  %ex = alloca ptr, align 8
  store ptr %file, ptr %ex, align 8
  br label %openStatementBody

openStatementBody:                                ; preds = %entry
  br label %openStatementExit

openStatementExit:                                ; preds = %openStatementBody
  %closeReturnValue = call i32 @fclose(ptr %file)
  ret i32 0
}

declare ptr @fopen(ptr, ptr)

declare i32 @fclose(ptr)
