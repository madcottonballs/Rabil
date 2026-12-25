; ModuleID = 'rabil'
source_filename = "rabil"
target triple = "x86_64-pc-windows-msvc"

@format = private unnamed_addr constant [4 x i8] c"%s\0A\00", align 1
@format.1 = private unnamed_addr constant [4 x i8] c"%s\0A\00", align 1
@format.2 = private unnamed_addr constant [4 x i8] c"%s\0A\00", align 1
@format.3 = private unnamed_addr constant [4 x i8] c"%s\0A\00", align 1
@format.4 = private unnamed_addr constant [4 x i8] c"%d\0A\00", align 1
@format.5 = private unnamed_addr constant [4 x i8] c"%s\0A\00", align 1
@format.6 = private unnamed_addr constant [4 x i8] c"%d\0A\00", align 1
@format.7 = private unnamed_addr constant [4 x i8] c"%s\0A\00", align 1

define ptr @slice.stringSliceGet(ptr %original, i32 %startIndex, i32 %endIndex) {
entry:
  %original1 = alloca ptr, align 8
  store ptr %original, ptr %original1, align 8
  %startIndex2 = alloca i32, align 4
  store i32 %startIndex, ptr %startIndex2, align 4
  %endIndex3 = alloca i32, align 4
  store i32 %endIndex, ptr %endIndex3, align 4
  %startIndex4 = load i32, ptr %startIndex2, align 4
  %intLessTmp = icmp slt i32 %startIndex4, 0
  br i1 %intLessTmp, label %then, label %merge

then:                                             ; preds = %entry
  %string.storage = alloca [125 x i8], align 1
  %string.ptr = getelementptr inbounds [125 x i8], ptr %string.storage, i32 0, i32 0
  %string.char.ptr = getelementptr inbounds i8, ptr %string.ptr, i32 0
  store i8 115, ptr %string.char.ptr, align 1
  %string.char.ptr5 = getelementptr inbounds i8, ptr %string.ptr, i32 1
  store i8 108, ptr %string.char.ptr5, align 1
  %string.char.ptr6 = getelementptr inbounds i8, ptr %string.ptr, i32 2
  store i8 105, ptr %string.char.ptr6, align 1
  %string.char.ptr7 = getelementptr inbounds i8, ptr %string.ptr, i32 3
  store i8 99, ptr %string.char.ptr7, align 1
  %string.char.ptr8 = getelementptr inbounds i8, ptr %string.ptr, i32 4
  store i8 101, ptr %string.char.ptr8, align 1
  %string.char.ptr9 = getelementptr inbounds i8, ptr %string.ptr, i32 5
  store i8 32, ptr %string.char.ptr9, align 1
  %string.char.ptr10 = getelementptr inbounds i8, ptr %string.ptr, i32 6
  store i8 108, ptr %string.char.ptr10, align 1
  %string.char.ptr11 = getelementptr inbounds i8, ptr %string.ptr, i32 7
  store i8 105, ptr %string.char.ptr11, align 1
  %string.char.ptr12 = getelementptr inbounds i8, ptr %string.ptr, i32 8
  store i8 98, ptr %string.char.ptr12, align 1
  %string.char.ptr13 = getelementptr inbounds i8, ptr %string.ptr, i32 9
  store i8 114, ptr %string.char.ptr13, align 1
  %string.char.ptr14 = getelementptr inbounds i8, ptr %string.ptr, i32 10
  store i8 97, ptr %string.char.ptr14, align 1
  %string.char.ptr15 = getelementptr inbounds i8, ptr %string.ptr, i32 11
  store i8 114, ptr %string.char.ptr15, align 1
  %string.char.ptr16 = getelementptr inbounds i8, ptr %string.ptr, i32 12
  store i8 121, ptr %string.char.ptr16, align 1
  %string.char.ptr17 = getelementptr inbounds i8, ptr %string.ptr, i32 13
  store i8 32, ptr %string.char.ptr17, align 1
  %string.char.ptr18 = getelementptr inbounds i8, ptr %string.ptr, i32 14
  store i8 101, ptr %string.char.ptr18, align 1
  %string.char.ptr19 = getelementptr inbounds i8, ptr %string.ptr, i32 15
  store i8 114, ptr %string.char.ptr19, align 1
  %string.char.ptr20 = getelementptr inbounds i8, ptr %string.ptr, i32 16
  store i8 114, ptr %string.char.ptr20, align 1
  %string.char.ptr21 = getelementptr inbounds i8, ptr %string.ptr, i32 17
  store i8 111, ptr %string.char.ptr21, align 1
  %string.char.ptr22 = getelementptr inbounds i8, ptr %string.ptr, i32 18
  store i8 114, ptr %string.char.ptr22, align 1
  %string.char.ptr23 = getelementptr inbounds i8, ptr %string.ptr, i32 19
  store i8 58, ptr %string.char.ptr23, align 1
  %string.char.ptr24 = getelementptr inbounds i8, ptr %string.ptr, i32 20
  store i8 32, ptr %string.char.ptr24, align 1
  %string.char.ptr25 = getelementptr inbounds i8, ptr %string.ptr, i32 21
  store i8 115, ptr %string.char.ptr25, align 1
  %string.char.ptr26 = getelementptr inbounds i8, ptr %string.ptr, i32 22
  store i8 116, ptr %string.char.ptr26, align 1
  %string.char.ptr27 = getelementptr inbounds i8, ptr %string.ptr, i32 23
  store i8 97, ptr %string.char.ptr27, align 1
  %string.char.ptr28 = getelementptr inbounds i8, ptr %string.ptr, i32 24
  store i8 114, ptr %string.char.ptr28, align 1
  %string.char.ptr29 = getelementptr inbounds i8, ptr %string.ptr, i32 25
  store i8 116, ptr %string.char.ptr29, align 1
  %string.char.ptr30 = getelementptr inbounds i8, ptr %string.ptr, i32 26
  store i8 73, ptr %string.char.ptr30, align 1
  %string.char.ptr31 = getelementptr inbounds i8, ptr %string.ptr, i32 27
  store i8 110, ptr %string.char.ptr31, align 1
  %string.char.ptr32 = getelementptr inbounds i8, ptr %string.ptr, i32 28
  store i8 100, ptr %string.char.ptr32, align 1
  %string.char.ptr33 = getelementptr inbounds i8, ptr %string.ptr, i32 29
  store i8 101, ptr %string.char.ptr33, align 1
  %string.char.ptr34 = getelementptr inbounds i8, ptr %string.ptr, i32 30
  store i8 120, ptr %string.char.ptr34, align 1
  %string.char.ptr35 = getelementptr inbounds i8, ptr %string.ptr, i32 31
  store i8 32, ptr %string.char.ptr35, align 1
  %string.char.ptr36 = getelementptr inbounds i8, ptr %string.ptr, i32 32
  store i8 105, ptr %string.char.ptr36, align 1
  %string.char.ptr37 = getelementptr inbounds i8, ptr %string.ptr, i32 33
  store i8 115, ptr %string.char.ptr37, align 1
  %string.char.ptr38 = getelementptr inbounds i8, ptr %string.ptr, i32 34
  store i8 32, ptr %string.char.ptr38, align 1
  %string.char.ptr39 = getelementptr inbounds i8, ptr %string.ptr, i32 35
  store i8 108, ptr %string.char.ptr39, align 1
  %string.char.ptr40 = getelementptr inbounds i8, ptr %string.ptr, i32 36
  store i8 101, ptr %string.char.ptr40, align 1
  %string.char.ptr41 = getelementptr inbounds i8, ptr %string.ptr, i32 37
  store i8 115, ptr %string.char.ptr41, align 1
  %string.char.ptr42 = getelementptr inbounds i8, ptr %string.ptr, i32 38
  store i8 115, ptr %string.char.ptr42, align 1
  %string.char.ptr43 = getelementptr inbounds i8, ptr %string.ptr, i32 39
  store i8 32, ptr %string.char.ptr43, align 1
  %string.char.ptr44 = getelementptr inbounds i8, ptr %string.ptr, i32 40
  store i8 116, ptr %string.char.ptr44, align 1
  %string.char.ptr45 = getelementptr inbounds i8, ptr %string.ptr, i32 41
  store i8 104, ptr %string.char.ptr45, align 1
  %string.char.ptr46 = getelementptr inbounds i8, ptr %string.ptr, i32 42
  store i8 97, ptr %string.char.ptr46, align 1
  %string.char.ptr47 = getelementptr inbounds i8, ptr %string.ptr, i32 43
  store i8 110, ptr %string.char.ptr47, align 1
  %string.char.ptr48 = getelementptr inbounds i8, ptr %string.ptr, i32 44
  store i8 32, ptr %string.char.ptr48, align 1
  %string.char.ptr49 = getelementptr inbounds i8, ptr %string.ptr, i32 45
  store i8 48, ptr %string.char.ptr49, align 1
  %string.char.ptr50 = getelementptr inbounds i8, ptr %string.ptr, i32 46
  store i8 46, ptr %string.char.ptr50, align 1
  %string.char.ptr51 = getelementptr inbounds i8, ptr %string.ptr, i32 47
  store i8 32, ptr %string.char.ptr51, align 1
  %string.char.ptr52 = getelementptr inbounds i8, ptr %string.ptr, i32 48
  store i8 82, ptr %string.char.ptr52, align 1
  %string.char.ptr53 = getelementptr inbounds i8, ptr %string.ptr, i32 49
  store i8 101, ptr %string.char.ptr53, align 1
  %string.char.ptr54 = getelementptr inbounds i8, ptr %string.ptr, i32 50
  store i8 116, ptr %string.char.ptr54, align 1
  %string.char.ptr55 = getelementptr inbounds i8, ptr %string.ptr, i32 51
  store i8 117, ptr %string.char.ptr55, align 1
  %string.char.ptr56 = getelementptr inbounds i8, ptr %string.ptr, i32 52
  store i8 114, ptr %string.char.ptr56, align 1
  %string.char.ptr57 = getelementptr inbounds i8, ptr %string.ptr, i32 53
  store i8 110, ptr %string.char.ptr57, align 1
  %string.char.ptr58 = getelementptr inbounds i8, ptr %string.ptr, i32 54
  store i8 101, ptr %string.char.ptr58, align 1
  %string.char.ptr59 = getelementptr inbounds i8, ptr %string.ptr, i32 55
  store i8 100, ptr %string.char.ptr59, align 1
  %string.char.ptr60 = getelementptr inbounds i8, ptr %string.ptr, i32 56
  store i8 32, ptr %string.char.ptr60, align 1
  %string.char.ptr61 = getelementptr inbounds i8, ptr %string.ptr, i32 57
  store i8 97, ptr %string.char.ptr61, align 1
  %string.char.ptr62 = getelementptr inbounds i8, ptr %string.ptr, i32 58
  store i8 110, ptr %string.char.ptr62, align 1
  %string.char.ptr63 = getelementptr inbounds i8, ptr %string.ptr, i32 59
  store i8 32, ptr %string.char.ptr63, align 1
  %string.char.ptr64 = getelementptr inbounds i8, ptr %string.ptr, i32 60
  store i8 101, ptr %string.char.ptr64, align 1
  %string.char.ptr65 = getelementptr inbounds i8, ptr %string.ptr, i32 61
  store i8 109, ptr %string.char.ptr65, align 1
  %string.char.ptr66 = getelementptr inbounds i8, ptr %string.ptr, i32 62
  store i8 112, ptr %string.char.ptr66, align 1
  %string.char.ptr67 = getelementptr inbounds i8, ptr %string.ptr, i32 63
  store i8 116, ptr %string.char.ptr67, align 1
  %string.char.ptr68 = getelementptr inbounds i8, ptr %string.ptr, i32 64
  store i8 121, ptr %string.char.ptr68, align 1
  %string.char.ptr69 = getelementptr inbounds i8, ptr %string.ptr, i32 65
  store i8 32, ptr %string.char.ptr69, align 1
  %string.char.ptr70 = getelementptr inbounds i8, ptr %string.ptr, i32 66
  store i8 115, ptr %string.char.ptr70, align 1
  %string.char.ptr71 = getelementptr inbounds i8, ptr %string.ptr, i32 67
  store i8 116, ptr %string.char.ptr71, align 1
  %string.char.ptr72 = getelementptr inbounds i8, ptr %string.ptr, i32 68
  store i8 114, ptr %string.char.ptr72, align 1
  %string.char.ptr73 = getelementptr inbounds i8, ptr %string.ptr, i32 69
  store i8 105, ptr %string.char.ptr73, align 1
  %string.char.ptr74 = getelementptr inbounds i8, ptr %string.ptr, i32 70
  store i8 110, ptr %string.char.ptr74, align 1
  %string.char.ptr75 = getelementptr inbounds i8, ptr %string.ptr, i32 71
  store i8 103, ptr %string.char.ptr75, align 1
  %string.char.ptr76 = getelementptr inbounds i8, ptr %string.ptr, i32 72
  store i8 44, ptr %string.char.ptr76, align 1
  %string.char.ptr77 = getelementptr inbounds i8, ptr %string.ptr, i32 73
  store i8 32, ptr %string.char.ptr77, align 1
  %string.char.ptr78 = getelementptr inbounds i8, ptr %string.ptr, i32 74
  store i8 119, ptr %string.char.ptr78, align 1
  %string.char.ptr79 = getelementptr inbounds i8, ptr %string.ptr, i32 75
  store i8 104, ptr %string.char.ptr79, align 1
  %string.char.ptr80 = getelementptr inbounds i8, ptr %string.ptr, i32 76
  store i8 105, ptr %string.char.ptr80, align 1
  %string.char.ptr81 = getelementptr inbounds i8, ptr %string.ptr, i32 77
  store i8 99, ptr %string.char.ptr81, align 1
  %string.char.ptr82 = getelementptr inbounds i8, ptr %string.ptr, i32 78
  store i8 104, ptr %string.char.ptr82, align 1
  %string.char.ptr83 = getelementptr inbounds i8, ptr %string.ptr, i32 79
  store i8 32, ptr %string.char.ptr83, align 1
  %string.char.ptr84 = getelementptr inbounds i8, ptr %string.ptr, i32 80
  store i8 105, ptr %string.char.ptr84, align 1
  %string.char.ptr85 = getelementptr inbounds i8, ptr %string.ptr, i32 81
  store i8 102, ptr %string.char.ptr85, align 1
  %string.char.ptr86 = getelementptr inbounds i8, ptr %string.ptr, i32 82
  store i8 32, ptr %string.char.ptr86, align 1
  %string.char.ptr87 = getelementptr inbounds i8, ptr %string.ptr, i32 83
  store i8 110, ptr %string.char.ptr87, align 1
  %string.char.ptr88 = getelementptr inbounds i8, ptr %string.ptr, i32 84
  store i8 111, ptr %string.char.ptr88, align 1
  %string.char.ptr89 = getelementptr inbounds i8, ptr %string.ptr, i32 85
  store i8 116, ptr %string.char.ptr89, align 1
  %string.char.ptr90 = getelementptr inbounds i8, ptr %string.ptr, i32 86
  store i8 32, ptr %string.char.ptr90, align 1
  %string.char.ptr91 = getelementptr inbounds i8, ptr %string.ptr, i32 87
  store i8 104, ptr %string.char.ptr91, align 1
  %string.char.ptr92 = getelementptr inbounds i8, ptr %string.ptr, i32 88
  store i8 97, ptr %string.char.ptr92, align 1
  %string.char.ptr93 = getelementptr inbounds i8, ptr %string.ptr, i32 89
  store i8 110, ptr %string.char.ptr93, align 1
  %string.char.ptr94 = getelementptr inbounds i8, ptr %string.ptr, i32 90
  store i8 100, ptr %string.char.ptr94, align 1
  %string.char.ptr95 = getelementptr inbounds i8, ptr %string.ptr, i32 91
  store i8 108, ptr %string.char.ptr95, align 1
  %string.char.ptr96 = getelementptr inbounds i8, ptr %string.ptr, i32 92
  store i8 101, ptr %string.char.ptr96, align 1
  %string.char.ptr97 = getelementptr inbounds i8, ptr %string.ptr, i32 93
  store i8 100, ptr %string.char.ptr97, align 1
  %string.char.ptr98 = getelementptr inbounds i8, ptr %string.ptr, i32 94
  store i8 32, ptr %string.char.ptr98, align 1
  %string.char.ptr99 = getelementptr inbounds i8, ptr %string.ptr, i32 95
  store i8 119, ptr %string.char.ptr99, align 1
  %string.char.ptr100 = getelementptr inbounds i8, ptr %string.ptr, i32 96
  store i8 105, ptr %string.char.ptr100, align 1
  %string.char.ptr101 = getelementptr inbounds i8, ptr %string.ptr, i32 97
  store i8 108, ptr %string.char.ptr101, align 1
  %string.char.ptr102 = getelementptr inbounds i8, ptr %string.ptr, i32 98
  store i8 108, ptr %string.char.ptr102, align 1
  %string.char.ptr103 = getelementptr inbounds i8, ptr %string.ptr, i32 99
  store i8 32, ptr %string.char.ptr103, align 1
  %string.char.ptr104 = getelementptr inbounds i8, ptr %string.ptr, i32 100
  store i8 99, ptr %string.char.ptr104, align 1
  %string.char.ptr105 = getelementptr inbounds i8, ptr %string.ptr, i32 101
  store i8 97, ptr %string.char.ptr105, align 1
  %string.char.ptr106 = getelementptr inbounds i8, ptr %string.ptr, i32 102
  store i8 117, ptr %string.char.ptr106, align 1
  %string.char.ptr107 = getelementptr inbounds i8, ptr %string.ptr, i32 103
  store i8 115, ptr %string.char.ptr107, align 1
  %string.char.ptr108 = getelementptr inbounds i8, ptr %string.ptr, i32 104
  store i8 101, ptr %string.char.ptr108, align 1
  %string.char.ptr109 = getelementptr inbounds i8, ptr %string.ptr, i32 105
  store i8 32, ptr %string.char.ptr109, align 1
  %string.char.ptr110 = getelementptr inbounds i8, ptr %string.ptr, i32 106
  store i8 117, ptr %string.char.ptr110, align 1
  %string.char.ptr111 = getelementptr inbounds i8, ptr %string.ptr, i32 107
  store i8 110, ptr %string.char.ptr111, align 1
  %string.char.ptr112 = getelementptr inbounds i8, ptr %string.ptr, i32 108
  store i8 100, ptr %string.char.ptr112, align 1
  %string.char.ptr113 = getelementptr inbounds i8, ptr %string.ptr, i32 109
  store i8 101, ptr %string.char.ptr113, align 1
  %string.char.ptr114 = getelementptr inbounds i8, ptr %string.ptr, i32 110
  store i8 102, ptr %string.char.ptr114, align 1
  %string.char.ptr115 = getelementptr inbounds i8, ptr %string.ptr, i32 111
  store i8 105, ptr %string.char.ptr115, align 1
  %string.char.ptr116 = getelementptr inbounds i8, ptr %string.ptr, i32 112
  store i8 110, ptr %string.char.ptr116, align 1
  %string.char.ptr117 = getelementptr inbounds i8, ptr %string.ptr, i32 113
  store i8 101, ptr %string.char.ptr117, align 1
  %string.char.ptr118 = getelementptr inbounds i8, ptr %string.ptr, i32 114
  store i8 100, ptr %string.char.ptr118, align 1
  %string.char.ptr119 = getelementptr inbounds i8, ptr %string.ptr, i32 115
  store i8 32, ptr %string.char.ptr119, align 1
  %string.char.ptr120 = getelementptr inbounds i8, ptr %string.ptr, i32 116
  store i8 98, ptr %string.char.ptr120, align 1
  %string.char.ptr121 = getelementptr inbounds i8, ptr %string.ptr, i32 117
  store i8 101, ptr %string.char.ptr121, align 1
  %string.char.ptr122 = getelementptr inbounds i8, ptr %string.ptr, i32 118
  store i8 104, ptr %string.char.ptr122, align 1
  %string.char.ptr123 = getelementptr inbounds i8, ptr %string.ptr, i32 119
  store i8 97, ptr %string.char.ptr123, align 1
  %string.char.ptr124 = getelementptr inbounds i8, ptr %string.ptr, i32 120
  store i8 118, ptr %string.char.ptr124, align 1
  %string.char.ptr125 = getelementptr inbounds i8, ptr %string.ptr, i32 121
  store i8 105, ptr %string.char.ptr125, align 1
  %string.char.ptr126 = getelementptr inbounds i8, ptr %string.ptr, i32 122
  store i8 111, ptr %string.char.ptr126, align 1
  %string.char.ptr127 = getelementptr inbounds i8, ptr %string.ptr, i32 123
  store i8 114, ptr %string.char.ptr127, align 1
  %string.char.ptr128 = getelementptr inbounds i8, ptr %string.ptr, i32 124
  store i8 0, ptr %string.char.ptr128, align 1
  %printresult = call i32 (ptr, ...) @printf(ptr @format, ptr %string.char.ptr)
  %string.storage129 = alloca [1 x i8], align 1
  %string.ptr130 = getelementptr inbounds [1 x i8], ptr %string.storage129, i32 0, i32 0
  %string.char.ptr131 = getelementptr inbounds i8, ptr %string.ptr130, i32 0
  store i8 0, ptr %string.char.ptr131, align 1
  ret ptr %string.char.ptr131

merge:                                            ; preds = %entry
  %startIndex132 = load i32, ptr %startIndex2, align 4
  %endIndex133 = load i32, ptr %endIndex3, align 4
  %intGreaterTmp = icmp sgt i32 %startIndex132, %endIndex133
  br i1 %intGreaterTmp, label %then134, label %merge135

then134:                                          ; preds = %merge
  %string.storage136 = alloca [192 x i8], align 1
  %string.ptr137 = getelementptr inbounds [192 x i8], ptr %string.storage136, i32 0, i32 0
  %string.char.ptr138 = getelementptr inbounds i8, ptr %string.ptr137, i32 0
  store i8 115, ptr %string.char.ptr138, align 1
  %string.char.ptr139 = getelementptr inbounds i8, ptr %string.ptr137, i32 1
  store i8 108, ptr %string.char.ptr139, align 1
  %string.char.ptr140 = getelementptr inbounds i8, ptr %string.ptr137, i32 2
  store i8 105, ptr %string.char.ptr140, align 1
  %string.char.ptr141 = getelementptr inbounds i8, ptr %string.ptr137, i32 3
  store i8 99, ptr %string.char.ptr141, align 1
  %string.char.ptr142 = getelementptr inbounds i8, ptr %string.ptr137, i32 4
  store i8 101, ptr %string.char.ptr142, align 1
  %string.char.ptr143 = getelementptr inbounds i8, ptr %string.ptr137, i32 5
  store i8 32, ptr %string.char.ptr143, align 1
  %string.char.ptr144 = getelementptr inbounds i8, ptr %string.ptr137, i32 6
  store i8 108, ptr %string.char.ptr144, align 1
  %string.char.ptr145 = getelementptr inbounds i8, ptr %string.ptr137, i32 7
  store i8 105, ptr %string.char.ptr145, align 1
  %string.char.ptr146 = getelementptr inbounds i8, ptr %string.ptr137, i32 8
  store i8 98, ptr %string.char.ptr146, align 1
  %string.char.ptr147 = getelementptr inbounds i8, ptr %string.ptr137, i32 9
  store i8 114, ptr %string.char.ptr147, align 1
  %string.char.ptr148 = getelementptr inbounds i8, ptr %string.ptr137, i32 10
  store i8 97, ptr %string.char.ptr148, align 1
  %string.char.ptr149 = getelementptr inbounds i8, ptr %string.ptr137, i32 11
  store i8 114, ptr %string.char.ptr149, align 1
  %string.char.ptr150 = getelementptr inbounds i8, ptr %string.ptr137, i32 12
  store i8 121, ptr %string.char.ptr150, align 1
  %string.char.ptr151 = getelementptr inbounds i8, ptr %string.ptr137, i32 13
  store i8 32, ptr %string.char.ptr151, align 1
  %string.char.ptr152 = getelementptr inbounds i8, ptr %string.ptr137, i32 14
  store i8 101, ptr %string.char.ptr152, align 1
  %string.char.ptr153 = getelementptr inbounds i8, ptr %string.ptr137, i32 15
  store i8 114, ptr %string.char.ptr153, align 1
  %string.char.ptr154 = getelementptr inbounds i8, ptr %string.ptr137, i32 16
  store i8 114, ptr %string.char.ptr154, align 1
  %string.char.ptr155 = getelementptr inbounds i8, ptr %string.ptr137, i32 17
  store i8 111, ptr %string.char.ptr155, align 1
  %string.char.ptr156 = getelementptr inbounds i8, ptr %string.ptr137, i32 18
  store i8 114, ptr %string.char.ptr156, align 1
  %string.char.ptr157 = getelementptr inbounds i8, ptr %string.ptr137, i32 19
  store i8 58, ptr %string.char.ptr157, align 1
  %string.char.ptr158 = getelementptr inbounds i8, ptr %string.ptr137, i32 20
  store i8 32, ptr %string.char.ptr158, align 1
  %string.char.ptr159 = getelementptr inbounds i8, ptr %string.ptr137, i32 21
  store i8 115, ptr %string.char.ptr159, align 1
  %string.char.ptr160 = getelementptr inbounds i8, ptr %string.ptr137, i32 22
  store i8 116, ptr %string.char.ptr160, align 1
  %string.char.ptr161 = getelementptr inbounds i8, ptr %string.ptr137, i32 23
  store i8 97, ptr %string.char.ptr161, align 1
  %string.char.ptr162 = getelementptr inbounds i8, ptr %string.ptr137, i32 24
  store i8 114, ptr %string.char.ptr162, align 1
  %string.char.ptr163 = getelementptr inbounds i8, ptr %string.ptr137, i32 25
  store i8 116, ptr %string.char.ptr163, align 1
  %string.char.ptr164 = getelementptr inbounds i8, ptr %string.ptr137, i32 26
  store i8 73, ptr %string.char.ptr164, align 1
  %string.char.ptr165 = getelementptr inbounds i8, ptr %string.ptr137, i32 27
  store i8 110, ptr %string.char.ptr165, align 1
  %string.char.ptr166 = getelementptr inbounds i8, ptr %string.ptr137, i32 28
  store i8 100, ptr %string.char.ptr166, align 1
  %string.char.ptr167 = getelementptr inbounds i8, ptr %string.ptr137, i32 29
  store i8 101, ptr %string.char.ptr167, align 1
  %string.char.ptr168 = getelementptr inbounds i8, ptr %string.ptr137, i32 30
  store i8 120, ptr %string.char.ptr168, align 1
  %string.char.ptr169 = getelementptr inbounds i8, ptr %string.ptr137, i32 31
  store i8 32, ptr %string.char.ptr169, align 1
  %string.char.ptr170 = getelementptr inbounds i8, ptr %string.ptr137, i32 32
  store i8 105, ptr %string.char.ptr170, align 1
  %string.char.ptr171 = getelementptr inbounds i8, ptr %string.ptr137, i32 33
  store i8 115, ptr %string.char.ptr171, align 1
  %string.char.ptr172 = getelementptr inbounds i8, ptr %string.ptr137, i32 34
  store i8 32, ptr %string.char.ptr172, align 1
  %string.char.ptr173 = getelementptr inbounds i8, ptr %string.ptr137, i32 35
  store i8 103, ptr %string.char.ptr173, align 1
  %string.char.ptr174 = getelementptr inbounds i8, ptr %string.ptr137, i32 36
  store i8 114, ptr %string.char.ptr174, align 1
  %string.char.ptr175 = getelementptr inbounds i8, ptr %string.ptr137, i32 37
  store i8 101, ptr %string.char.ptr175, align 1
  %string.char.ptr176 = getelementptr inbounds i8, ptr %string.ptr137, i32 38
  store i8 97, ptr %string.char.ptr176, align 1
  %string.char.ptr177 = getelementptr inbounds i8, ptr %string.ptr137, i32 39
  store i8 116, ptr %string.char.ptr177, align 1
  %string.char.ptr178 = getelementptr inbounds i8, ptr %string.ptr137, i32 40
  store i8 101, ptr %string.char.ptr178, align 1
  %string.char.ptr179 = getelementptr inbounds i8, ptr %string.ptr137, i32 41
  store i8 114, ptr %string.char.ptr179, align 1
  %string.char.ptr180 = getelementptr inbounds i8, ptr %string.ptr137, i32 42
  store i8 32, ptr %string.char.ptr180, align 1
  %string.char.ptr181 = getelementptr inbounds i8, ptr %string.ptr137, i32 43
  store i8 116, ptr %string.char.ptr181, align 1
  %string.char.ptr182 = getelementptr inbounds i8, ptr %string.ptr137, i32 44
  store i8 104, ptr %string.char.ptr182, align 1
  %string.char.ptr183 = getelementptr inbounds i8, ptr %string.ptr137, i32 45
  store i8 97, ptr %string.char.ptr183, align 1
  %string.char.ptr184 = getelementptr inbounds i8, ptr %string.ptr137, i32 46
  store i8 110, ptr %string.char.ptr184, align 1
  %string.char.ptr185 = getelementptr inbounds i8, ptr %string.ptr137, i32 47
  store i8 32, ptr %string.char.ptr185, align 1
  %string.char.ptr186 = getelementptr inbounds i8, ptr %string.ptr137, i32 48
  store i8 101, ptr %string.char.ptr186, align 1
  %string.char.ptr187 = getelementptr inbounds i8, ptr %string.ptr137, i32 49
  store i8 110, ptr %string.char.ptr187, align 1
  %string.char.ptr188 = getelementptr inbounds i8, ptr %string.ptr137, i32 50
  store i8 100, ptr %string.char.ptr188, align 1
  %string.char.ptr189 = getelementptr inbounds i8, ptr %string.ptr137, i32 51
  store i8 73, ptr %string.char.ptr189, align 1
  %string.char.ptr190 = getelementptr inbounds i8, ptr %string.ptr137, i32 52
  store i8 110, ptr %string.char.ptr190, align 1
  %string.char.ptr191 = getelementptr inbounds i8, ptr %string.ptr137, i32 53
  store i8 100, ptr %string.char.ptr191, align 1
  %string.char.ptr192 = getelementptr inbounds i8, ptr %string.ptr137, i32 54
  store i8 101, ptr %string.char.ptr192, align 1
  %string.char.ptr193 = getelementptr inbounds i8, ptr %string.ptr137, i32 55
  store i8 120, ptr %string.char.ptr193, align 1
  %string.char.ptr194 = getelementptr inbounds i8, ptr %string.ptr137, i32 56
  store i8 46, ptr %string.char.ptr194, align 1
  %string.char.ptr195 = getelementptr inbounds i8, ptr %string.ptr137, i32 57
  store i8 32, ptr %string.char.ptr195, align 1
  %string.char.ptr196 = getelementptr inbounds i8, ptr %string.ptr137, i32 58
  store i8 84, ptr %string.char.ptr196, align 1
  %string.char.ptr197 = getelementptr inbounds i8, ptr %string.ptr137, i32 59
  store i8 104, ptr %string.char.ptr197, align 1
  %string.char.ptr198 = getelementptr inbounds i8, ptr %string.ptr137, i32 60
  store i8 101, ptr %string.char.ptr198, align 1
  %string.char.ptr199 = getelementptr inbounds i8, ptr %string.ptr137, i32 61
  store i8 32, ptr %string.char.ptr199, align 1
  %string.char.ptr200 = getelementptr inbounds i8, ptr %string.ptr137, i32 62
  store i8 115, ptr %string.char.ptr200, align 1
  %string.char.ptr201 = getelementptr inbounds i8, ptr %string.ptr137, i32 63
  store i8 116, ptr %string.char.ptr201, align 1
  %string.char.ptr202 = getelementptr inbounds i8, ptr %string.ptr137, i32 64
  store i8 97, ptr %string.char.ptr202, align 1
  %string.char.ptr203 = getelementptr inbounds i8, ptr %string.ptr137, i32 65
  store i8 114, ptr %string.char.ptr203, align 1
  %string.char.ptr204 = getelementptr inbounds i8, ptr %string.ptr137, i32 66
  store i8 116, ptr %string.char.ptr204, align 1
  %string.char.ptr205 = getelementptr inbounds i8, ptr %string.ptr137, i32 67
  store i8 32, ptr %string.char.ptr205, align 1
  %string.char.ptr206 = getelementptr inbounds i8, ptr %string.ptr137, i32 68
  store i8 105, ptr %string.char.ptr206, align 1
  %string.char.ptr207 = getelementptr inbounds i8, ptr %string.ptr137, i32 69
  store i8 110, ptr %string.char.ptr207, align 1
  %string.char.ptr208 = getelementptr inbounds i8, ptr %string.ptr137, i32 70
  store i8 100, ptr %string.char.ptr208, align 1
  %string.char.ptr209 = getelementptr inbounds i8, ptr %string.ptr137, i32 71
  store i8 101, ptr %string.char.ptr209, align 1
  %string.char.ptr210 = getelementptr inbounds i8, ptr %string.ptr137, i32 72
  store i8 120, ptr %string.char.ptr210, align 1
  %string.char.ptr211 = getelementptr inbounds i8, ptr %string.ptr137, i32 73
  store i8 32, ptr %string.char.ptr211, align 1
  %string.char.ptr212 = getelementptr inbounds i8, ptr %string.ptr137, i32 74
  store i8 109, ptr %string.char.ptr212, align 1
  %string.char.ptr213 = getelementptr inbounds i8, ptr %string.ptr137, i32 75
  store i8 117, ptr %string.char.ptr213, align 1
  %string.char.ptr214 = getelementptr inbounds i8, ptr %string.ptr137, i32 76
  store i8 115, ptr %string.char.ptr214, align 1
  %string.char.ptr215 = getelementptr inbounds i8, ptr %string.ptr137, i32 77
  store i8 116, ptr %string.char.ptr215, align 1
  %string.char.ptr216 = getelementptr inbounds i8, ptr %string.ptr137, i32 78
  store i8 32, ptr %string.char.ptr216, align 1
  %string.char.ptr217 = getelementptr inbounds i8, ptr %string.ptr137, i32 79
  store i8 98, ptr %string.char.ptr217, align 1
  %string.char.ptr218 = getelementptr inbounds i8, ptr %string.ptr137, i32 80
  store i8 101, ptr %string.char.ptr218, align 1
  %string.char.ptr219 = getelementptr inbounds i8, ptr %string.ptr137, i32 81
  store i8 32, ptr %string.char.ptr219, align 1
  %string.char.ptr220 = getelementptr inbounds i8, ptr %string.ptr137, i32 82
  store i8 108, ptr %string.char.ptr220, align 1
  %string.char.ptr221 = getelementptr inbounds i8, ptr %string.ptr137, i32 83
  store i8 101, ptr %string.char.ptr221, align 1
  %string.char.ptr222 = getelementptr inbounds i8, ptr %string.ptr137, i32 84
  store i8 115, ptr %string.char.ptr222, align 1
  %string.char.ptr223 = getelementptr inbounds i8, ptr %string.ptr137, i32 85
  store i8 115, ptr %string.char.ptr223, align 1
  %string.char.ptr224 = getelementptr inbounds i8, ptr %string.ptr137, i32 86
  store i8 32, ptr %string.char.ptr224, align 1
  %string.char.ptr225 = getelementptr inbounds i8, ptr %string.ptr137, i32 87
  store i8 116, ptr %string.char.ptr225, align 1
  %string.char.ptr226 = getelementptr inbounds i8, ptr %string.ptr137, i32 88
  store i8 104, ptr %string.char.ptr226, align 1
  %string.char.ptr227 = getelementptr inbounds i8, ptr %string.ptr137, i32 89
  store i8 97, ptr %string.char.ptr227, align 1
  %string.char.ptr228 = getelementptr inbounds i8, ptr %string.ptr137, i32 90
  store i8 110, ptr %string.char.ptr228, align 1
  %string.char.ptr229 = getelementptr inbounds i8, ptr %string.ptr137, i32 91
  store i8 32, ptr %string.char.ptr229, align 1
  %string.char.ptr230 = getelementptr inbounds i8, ptr %string.ptr137, i32 92
  store i8 111, ptr %string.char.ptr230, align 1
  %string.char.ptr231 = getelementptr inbounds i8, ptr %string.ptr137, i32 93
  store i8 114, ptr %string.char.ptr231, align 1
  %string.char.ptr232 = getelementptr inbounds i8, ptr %string.ptr137, i32 94
  store i8 32, ptr %string.char.ptr232, align 1
  %string.char.ptr233 = getelementptr inbounds i8, ptr %string.ptr137, i32 95
  store i8 101, ptr %string.char.ptr233, align 1
  %string.char.ptr234 = getelementptr inbounds i8, ptr %string.ptr137, i32 96
  store i8 113, ptr %string.char.ptr234, align 1
  %string.char.ptr235 = getelementptr inbounds i8, ptr %string.ptr137, i32 97
  store i8 117, ptr %string.char.ptr235, align 1
  %string.char.ptr236 = getelementptr inbounds i8, ptr %string.ptr137, i32 98
  store i8 97, ptr %string.char.ptr236, align 1
  %string.char.ptr237 = getelementptr inbounds i8, ptr %string.ptr137, i32 99
  store i8 108, ptr %string.char.ptr237, align 1
  %string.char.ptr238 = getelementptr inbounds i8, ptr %string.ptr137, i32 100
  store i8 32, ptr %string.char.ptr238, align 1
  %string.char.ptr239 = getelementptr inbounds i8, ptr %string.ptr137, i32 101
  store i8 116, ptr %string.char.ptr239, align 1
  %string.char.ptr240 = getelementptr inbounds i8, ptr %string.ptr137, i32 102
  store i8 111, ptr %string.char.ptr240, align 1
  %string.char.ptr241 = getelementptr inbounds i8, ptr %string.ptr137, i32 103
  store i8 32, ptr %string.char.ptr241, align 1
  %string.char.ptr242 = getelementptr inbounds i8, ptr %string.ptr137, i32 104
  store i8 101, ptr %string.char.ptr242, align 1
  %string.char.ptr243 = getelementptr inbounds i8, ptr %string.ptr137, i32 105
  store i8 110, ptr %string.char.ptr243, align 1
  %string.char.ptr244 = getelementptr inbounds i8, ptr %string.ptr137, i32 106
  store i8 100, ptr %string.char.ptr244, align 1
  %string.char.ptr245 = getelementptr inbounds i8, ptr %string.ptr137, i32 107
  store i8 32, ptr %string.char.ptr245, align 1
  %string.char.ptr246 = getelementptr inbounds i8, ptr %string.ptr137, i32 108
  store i8 105, ptr %string.char.ptr246, align 1
  %string.char.ptr247 = getelementptr inbounds i8, ptr %string.ptr137, i32 109
  store i8 110, ptr %string.char.ptr247, align 1
  %string.char.ptr248 = getelementptr inbounds i8, ptr %string.ptr137, i32 110
  store i8 100, ptr %string.char.ptr248, align 1
  %string.char.ptr249 = getelementptr inbounds i8, ptr %string.ptr137, i32 111
  store i8 101, ptr %string.char.ptr249, align 1
  %string.char.ptr250 = getelementptr inbounds i8, ptr %string.ptr137, i32 112
  store i8 120, ptr %string.char.ptr250, align 1
  %string.char.ptr251 = getelementptr inbounds i8, ptr %string.ptr137, i32 113
  store i8 46, ptr %string.char.ptr251, align 1
  %string.char.ptr252 = getelementptr inbounds i8, ptr %string.ptr137, i32 114
  store i8 32, ptr %string.char.ptr252, align 1
  %string.char.ptr253 = getelementptr inbounds i8, ptr %string.ptr137, i32 115
  store i8 82, ptr %string.char.ptr253, align 1
  %string.char.ptr254 = getelementptr inbounds i8, ptr %string.ptr137, i32 116
  store i8 101, ptr %string.char.ptr254, align 1
  %string.char.ptr255 = getelementptr inbounds i8, ptr %string.ptr137, i32 117
  store i8 116, ptr %string.char.ptr255, align 1
  %string.char.ptr256 = getelementptr inbounds i8, ptr %string.ptr137, i32 118
  store i8 117, ptr %string.char.ptr256, align 1
  %string.char.ptr257 = getelementptr inbounds i8, ptr %string.ptr137, i32 119
  store i8 114, ptr %string.char.ptr257, align 1
  %string.char.ptr258 = getelementptr inbounds i8, ptr %string.ptr137, i32 120
  store i8 110, ptr %string.char.ptr258, align 1
  %string.char.ptr259 = getelementptr inbounds i8, ptr %string.ptr137, i32 121
  store i8 101, ptr %string.char.ptr259, align 1
  %string.char.ptr260 = getelementptr inbounds i8, ptr %string.ptr137, i32 122
  store i8 100, ptr %string.char.ptr260, align 1
  %string.char.ptr261 = getelementptr inbounds i8, ptr %string.ptr137, i32 123
  store i8 32, ptr %string.char.ptr261, align 1
  %string.char.ptr262 = getelementptr inbounds i8, ptr %string.ptr137, i32 124
  store i8 97, ptr %string.char.ptr262, align 1
  %string.char.ptr263 = getelementptr inbounds i8, ptr %string.ptr137, i32 125
  store i8 110, ptr %string.char.ptr263, align 1
  %string.char.ptr264 = getelementptr inbounds i8, ptr %string.ptr137, i32 126
  store i8 32, ptr %string.char.ptr264, align 1
  %string.char.ptr265 = getelementptr inbounds i8, ptr %string.ptr137, i32 127
  store i8 101, ptr %string.char.ptr265, align 1
  %string.char.ptr266 = getelementptr inbounds i8, ptr %string.ptr137, i32 128
  store i8 109, ptr %string.char.ptr266, align 1
  %string.char.ptr267 = getelementptr inbounds i8, ptr %string.ptr137, i32 129
  store i8 112, ptr %string.char.ptr267, align 1
  %string.char.ptr268 = getelementptr inbounds i8, ptr %string.ptr137, i32 130
  store i8 116, ptr %string.char.ptr268, align 1
  %string.char.ptr269 = getelementptr inbounds i8, ptr %string.ptr137, i32 131
  store i8 121, ptr %string.char.ptr269, align 1
  %string.char.ptr270 = getelementptr inbounds i8, ptr %string.ptr137, i32 132
  store i8 32, ptr %string.char.ptr270, align 1
  %string.char.ptr271 = getelementptr inbounds i8, ptr %string.ptr137, i32 133
  store i8 115, ptr %string.char.ptr271, align 1
  %string.char.ptr272 = getelementptr inbounds i8, ptr %string.ptr137, i32 134
  store i8 116, ptr %string.char.ptr272, align 1
  %string.char.ptr273 = getelementptr inbounds i8, ptr %string.ptr137, i32 135
  store i8 114, ptr %string.char.ptr273, align 1
  %string.char.ptr274 = getelementptr inbounds i8, ptr %string.ptr137, i32 136
  store i8 105, ptr %string.char.ptr274, align 1
  %string.char.ptr275 = getelementptr inbounds i8, ptr %string.ptr137, i32 137
  store i8 110, ptr %string.char.ptr275, align 1
  %string.char.ptr276 = getelementptr inbounds i8, ptr %string.ptr137, i32 138
  store i8 103, ptr %string.char.ptr276, align 1
  %string.char.ptr277 = getelementptr inbounds i8, ptr %string.ptr137, i32 139
  store i8 44, ptr %string.char.ptr277, align 1
  %string.char.ptr278 = getelementptr inbounds i8, ptr %string.ptr137, i32 140
  store i8 32, ptr %string.char.ptr278, align 1
  %string.char.ptr279 = getelementptr inbounds i8, ptr %string.ptr137, i32 141
  store i8 119, ptr %string.char.ptr279, align 1
  %string.char.ptr280 = getelementptr inbounds i8, ptr %string.ptr137, i32 142
  store i8 104, ptr %string.char.ptr280, align 1
  %string.char.ptr281 = getelementptr inbounds i8, ptr %string.ptr137, i32 143
  store i8 105, ptr %string.char.ptr281, align 1
  %string.char.ptr282 = getelementptr inbounds i8, ptr %string.ptr137, i32 144
  store i8 99, ptr %string.char.ptr282, align 1
  %string.char.ptr283 = getelementptr inbounds i8, ptr %string.ptr137, i32 145
  store i8 104, ptr %string.char.ptr283, align 1
  %string.char.ptr284 = getelementptr inbounds i8, ptr %string.ptr137, i32 146
  store i8 32, ptr %string.char.ptr284, align 1
  %string.char.ptr285 = getelementptr inbounds i8, ptr %string.ptr137, i32 147
  store i8 105, ptr %string.char.ptr285, align 1
  %string.char.ptr286 = getelementptr inbounds i8, ptr %string.ptr137, i32 148
  store i8 102, ptr %string.char.ptr286, align 1
  %string.char.ptr287 = getelementptr inbounds i8, ptr %string.ptr137, i32 149
  store i8 32, ptr %string.char.ptr287, align 1
  %string.char.ptr288 = getelementptr inbounds i8, ptr %string.ptr137, i32 150
  store i8 110, ptr %string.char.ptr288, align 1
  %string.char.ptr289 = getelementptr inbounds i8, ptr %string.ptr137, i32 151
  store i8 111, ptr %string.char.ptr289, align 1
  %string.char.ptr290 = getelementptr inbounds i8, ptr %string.ptr137, i32 152
  store i8 116, ptr %string.char.ptr290, align 1
  %string.char.ptr291 = getelementptr inbounds i8, ptr %string.ptr137, i32 153
  store i8 32, ptr %string.char.ptr291, align 1
  %string.char.ptr292 = getelementptr inbounds i8, ptr %string.ptr137, i32 154
  store i8 104, ptr %string.char.ptr292, align 1
  %string.char.ptr293 = getelementptr inbounds i8, ptr %string.ptr137, i32 155
  store i8 97, ptr %string.char.ptr293, align 1
  %string.char.ptr294 = getelementptr inbounds i8, ptr %string.ptr137, i32 156
  store i8 110, ptr %string.char.ptr294, align 1
  %string.char.ptr295 = getelementptr inbounds i8, ptr %string.ptr137, i32 157
  store i8 100, ptr %string.char.ptr295, align 1
  %string.char.ptr296 = getelementptr inbounds i8, ptr %string.ptr137, i32 158
  store i8 108, ptr %string.char.ptr296, align 1
  %string.char.ptr297 = getelementptr inbounds i8, ptr %string.ptr137, i32 159
  store i8 101, ptr %string.char.ptr297, align 1
  %string.char.ptr298 = getelementptr inbounds i8, ptr %string.ptr137, i32 160
  store i8 100, ptr %string.char.ptr298, align 1
  %string.char.ptr299 = getelementptr inbounds i8, ptr %string.ptr137, i32 161
  store i8 32, ptr %string.char.ptr299, align 1
  %string.char.ptr300 = getelementptr inbounds i8, ptr %string.ptr137, i32 162
  store i8 119, ptr %string.char.ptr300, align 1
  %string.char.ptr301 = getelementptr inbounds i8, ptr %string.ptr137, i32 163
  store i8 105, ptr %string.char.ptr301, align 1
  %string.char.ptr302 = getelementptr inbounds i8, ptr %string.ptr137, i32 164
  store i8 108, ptr %string.char.ptr302, align 1
  %string.char.ptr303 = getelementptr inbounds i8, ptr %string.ptr137, i32 165
  store i8 108, ptr %string.char.ptr303, align 1
  %string.char.ptr304 = getelementptr inbounds i8, ptr %string.ptr137, i32 166
  store i8 32, ptr %string.char.ptr304, align 1
  %string.char.ptr305 = getelementptr inbounds i8, ptr %string.ptr137, i32 167
  store i8 99, ptr %string.char.ptr305, align 1
  %string.char.ptr306 = getelementptr inbounds i8, ptr %string.ptr137, i32 168
  store i8 97, ptr %string.char.ptr306, align 1
  %string.char.ptr307 = getelementptr inbounds i8, ptr %string.ptr137, i32 169
  store i8 117, ptr %string.char.ptr307, align 1
  %string.char.ptr308 = getelementptr inbounds i8, ptr %string.ptr137, i32 170
  store i8 115, ptr %string.char.ptr308, align 1
  %string.char.ptr309 = getelementptr inbounds i8, ptr %string.ptr137, i32 171
  store i8 101, ptr %string.char.ptr309, align 1
  %string.char.ptr310 = getelementptr inbounds i8, ptr %string.ptr137, i32 172
  store i8 32, ptr %string.char.ptr310, align 1
  %string.char.ptr311 = getelementptr inbounds i8, ptr %string.ptr137, i32 173
  store i8 117, ptr %string.char.ptr311, align 1
  %string.char.ptr312 = getelementptr inbounds i8, ptr %string.ptr137, i32 174
  store i8 110, ptr %string.char.ptr312, align 1
  %string.char.ptr313 = getelementptr inbounds i8, ptr %string.ptr137, i32 175
  store i8 100, ptr %string.char.ptr313, align 1
  %string.char.ptr314 = getelementptr inbounds i8, ptr %string.ptr137, i32 176
  store i8 101, ptr %string.char.ptr314, align 1
  %string.char.ptr315 = getelementptr inbounds i8, ptr %string.ptr137, i32 177
  store i8 102, ptr %string.char.ptr315, align 1
  %string.char.ptr316 = getelementptr inbounds i8, ptr %string.ptr137, i32 178
  store i8 105, ptr %string.char.ptr316, align 1
  %string.char.ptr317 = getelementptr inbounds i8, ptr %string.ptr137, i32 179
  store i8 110, ptr %string.char.ptr317, align 1
  %string.char.ptr318 = getelementptr inbounds i8, ptr %string.ptr137, i32 180
  store i8 101, ptr %string.char.ptr318, align 1
  %string.char.ptr319 = getelementptr inbounds i8, ptr %string.ptr137, i32 181
  store i8 100, ptr %string.char.ptr319, align 1
  %string.char.ptr320 = getelementptr inbounds i8, ptr %string.ptr137, i32 182
  store i8 32, ptr %string.char.ptr320, align 1
  %string.char.ptr321 = getelementptr inbounds i8, ptr %string.ptr137, i32 183
  store i8 98, ptr %string.char.ptr321, align 1
  %string.char.ptr322 = getelementptr inbounds i8, ptr %string.ptr137, i32 184
  store i8 101, ptr %string.char.ptr322, align 1
  %string.char.ptr323 = getelementptr inbounds i8, ptr %string.ptr137, i32 185
  store i8 104, ptr %string.char.ptr323, align 1
  %string.char.ptr324 = getelementptr inbounds i8, ptr %string.ptr137, i32 186
  store i8 97, ptr %string.char.ptr324, align 1
  %string.char.ptr325 = getelementptr inbounds i8, ptr %string.ptr137, i32 187
  store i8 118, ptr %string.char.ptr325, align 1
  %string.char.ptr326 = getelementptr inbounds i8, ptr %string.ptr137, i32 188
  store i8 105, ptr %string.char.ptr326, align 1
  %string.char.ptr327 = getelementptr inbounds i8, ptr %string.ptr137, i32 189
  store i8 111, ptr %string.char.ptr327, align 1
  %string.char.ptr328 = getelementptr inbounds i8, ptr %string.ptr137, i32 190
  store i8 114, ptr %string.char.ptr328, align 1
  %string.char.ptr329 = getelementptr inbounds i8, ptr %string.ptr137, i32 191
  store i8 0, ptr %string.char.ptr329, align 1
  %printresult330 = call i32 (ptr, ...) @printf(ptr @format.1, ptr %string.char.ptr138)
  %string.storage331 = alloca [1 x i8], align 1
  %string.ptr332 = getelementptr inbounds [1 x i8], ptr %string.storage331, i32 0, i32 0
  %string.char.ptr333 = getelementptr inbounds i8, ptr %string.ptr332, i32 0
  store i8 0, ptr %string.char.ptr333, align 1
  ret ptr %string.char.ptr333

merge135:                                         ; preds = %merge
  %endIndex334 = load i32, ptr %endIndex3, align 4
  %startIndex335 = load i32, ptr %startIndex2, align 4
  %subtmp = sub i32 %endIndex334, %startIndex335
  %indexRange = alloca i32, align 4
  store i32 %subtmp, ptr %indexRange, align 4
  %indexRange336 = load i32, ptr %indexRange, align 4
  %addtmp = add i32 %indexRange336, 1
  %malloc.size = sext i32 %addtmp to i64
  %malloc.result = call ptr @malloc(i64 %malloc.size)
  %newString = alloca ptr, align 8
  store ptr %malloc.result, ptr %newString, align 8
  %startIndex337 = load i32, ptr %startIndex2, align 4
  %i = alloca i32, align 4
  store i32 %startIndex337, ptr %i, align 4
  %outputIndex = alloca i32, align 4
  store i32 0, ptr %outputIndex, align 4
  br label %whileConditional

whileConditional:                                 ; preds = %whileBody, %merge135
  %i338 = load i32, ptr %i, align 4
  %endIndex339 = load i32, ptr %endIndex3, align 4
  %intLessTmp340 = icmp slt i32 %i338, %endIndex339
  br i1 %intLessTmp340, label %whileBody, label %whileMerge

whileBody:                                        ; preds = %whileConditional
  %array.ptr = load ptr, ptr %original1, align 8
  %i341 = load i32, ptr %i, align 4
  %char.ptr = getelementptr inbounds i8, ptr %array.ptr, i32 %i341
  %element = load i8, ptr %char.ptr, align 1
  %outputIndex342 = load i32, ptr %outputIndex, align 4
  %obj.ptr = load ptr, ptr %newString, align 8
  %byte.ptr = getelementptr inbounds i8, ptr %obj.ptr, i32 %outputIndex342
  store i8 %element, ptr %byte.ptr, align 1
  %tempValOfVar = load i32, ptr %outputIndex, align 4
  %comaddtmp = add i32 %tempValOfVar, 1
  store i32 %comaddtmp, ptr %outputIndex, align 4
  %tempValOfVar343 = load i32, ptr %i, align 4
  %comaddtmp344 = add i32 %tempValOfVar343, 1
  store i32 %comaddtmp344, ptr %i, align 4
  br label %whileConditional

whileMerge:                                       ; preds = %whileConditional
  %indexRange345 = load i32, ptr %indexRange, align 4
  %obj.ptr346 = load ptr, ptr %newString, align 8
  %byte.ptr347 = getelementptr inbounds i8, ptr %obj.ptr346, i32 %indexRange345
  store i8 0, ptr %byte.ptr347, align 1
  %newString348 = load ptr, ptr %newString, align 8
  ret ptr %newString348
}

declare i32 @printf(ptr, ...)

declare ptr @malloc(i64)

define ptr @strings.concat(ptr %str1, ptr %str2) {
entry:
  %str11 = alloca ptr, align 8
  store ptr %str1, ptr %str11, align 8
  %str22 = alloca ptr, align 8
  store ptr %str2, ptr %str22, align 8
  %str13 = load ptr, ptr %str11, align 8
  %calltmp = call i32 @strings.strLength(ptr %str13)
  %str1Length = alloca i32, align 4
  store i32 %calltmp, ptr %str1Length, align 4
  %str24 = load ptr, ptr %str22, align 8
  %calltmp5 = call i32 @strings.strLength(ptr %str24)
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

define i32 @strings.strLength(ptr %definition) {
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

define i1 @strings.comp(ptr %str1, ptr %str2) {
entry:
  %str11 = alloca ptr, align 8
  store ptr %str1, ptr %str11, align 8
  %str22 = alloca ptr, align 8
  store ptr %str2, ptr %str22, align 8
  %str13 = load ptr, ptr %str11, align 8
  %calltmp = call i32 @strings.strLength(ptr %str13)
  %lengthOfStr1 = alloca i32, align 4
  store i32 %calltmp, ptr %lengthOfStr1, align 4
  %lengthOfStr14 = load i32, ptr %lengthOfStr1, align 4
  %str25 = load ptr, ptr %str22, align 8
  %calltmp6 = call i32 @strings.strLength(ptr %str25)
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

define ptr @strings.replace(ptr %core, ptr %replacee, ptr %replaced) {
entry:
  %core1 = alloca ptr, align 8
  store ptr %core, ptr %core1, align 8
  %replacee2 = alloca ptr, align 8
  store ptr %replacee, ptr %replacee2, align 8
  %replaced3 = alloca ptr, align 8
  store ptr %replaced, ptr %replaced3, align 8
  %replacee4 = load ptr, ptr %replacee2, align 8
  %string.storage = alloca [1 x i8], align 1
  %string.ptr = getelementptr inbounds [1 x i8], ptr %string.storage, i32 0, i32 0
  %string.char.ptr = getelementptr inbounds i8, ptr %string.ptr, i32 0
  store i8 0, ptr %string.char.ptr, align 1
  %calltmp = call i1 @strings.comp(ptr %replacee4, ptr %string.char.ptr)
  br i1 %calltmp, label %then, label %merge

then:                                             ; preds = %entry
  %string.storage5 = alloca [73 x i8], align 1
  %string.ptr6 = getelementptr inbounds [73 x i8], ptr %string.storage5, i32 0, i32 0
  %string.char.ptr7 = getelementptr inbounds i8, ptr %string.ptr6, i32 0
  store i8 83, ptr %string.char.ptr7, align 1
  %string.char.ptr8 = getelementptr inbounds i8, ptr %string.ptr6, i32 1
  store i8 116, ptr %string.char.ptr8, align 1
  %string.char.ptr9 = getelementptr inbounds i8, ptr %string.ptr6, i32 2
  store i8 114, ptr %string.char.ptr9, align 1
  %string.char.ptr10 = getelementptr inbounds i8, ptr %string.ptr6, i32 3
  store i8 105, ptr %string.char.ptr10, align 1
  %string.char.ptr11 = getelementptr inbounds i8, ptr %string.ptr6, i32 4
  store i8 110, ptr %string.char.ptr11, align 1
  %string.char.ptr12 = getelementptr inbounds i8, ptr %string.ptr6, i32 5
  store i8 103, ptr %string.char.ptr12, align 1
  %string.char.ptr13 = getelementptr inbounds i8, ptr %string.ptr6, i32 6
  store i8 115, ptr %string.char.ptr13, align 1
  %string.char.ptr14 = getelementptr inbounds i8, ptr %string.ptr6, i32 7
  store i8 32, ptr %string.char.ptr14, align 1
  %string.char.ptr15 = getelementptr inbounds i8, ptr %string.ptr6, i32 8
  store i8 108, ptr %string.char.ptr15, align 1
  %string.char.ptr16 = getelementptr inbounds i8, ptr %string.ptr6, i32 9
  store i8 105, ptr %string.char.ptr16, align 1
  %string.char.ptr17 = getelementptr inbounds i8, ptr %string.ptr6, i32 10
  store i8 98, ptr %string.char.ptr17, align 1
  %string.char.ptr18 = getelementptr inbounds i8, ptr %string.ptr6, i32 11
  store i8 114, ptr %string.char.ptr18, align 1
  %string.char.ptr19 = getelementptr inbounds i8, ptr %string.ptr6, i32 12
  store i8 97, ptr %string.char.ptr19, align 1
  %string.char.ptr20 = getelementptr inbounds i8, ptr %string.ptr6, i32 13
  store i8 114, ptr %string.char.ptr20, align 1
  %string.char.ptr21 = getelementptr inbounds i8, ptr %string.ptr6, i32 14
  store i8 121, ptr %string.char.ptr21, align 1
  %string.char.ptr22 = getelementptr inbounds i8, ptr %string.ptr6, i32 15
  store i8 58, ptr %string.char.ptr22, align 1
  %string.char.ptr23 = getelementptr inbounds i8, ptr %string.ptr6, i32 16
  store i8 32, ptr %string.char.ptr23, align 1
  %string.char.ptr24 = getelementptr inbounds i8, ptr %string.ptr6, i32 17
  store i8 114, ptr %string.char.ptr24, align 1
  %string.char.ptr25 = getelementptr inbounds i8, ptr %string.ptr6, i32 18
  store i8 101, ptr %string.char.ptr25, align 1
  %string.char.ptr26 = getelementptr inbounds i8, ptr %string.ptr6, i32 19
  store i8 112, ptr %string.char.ptr26, align 1
  %string.char.ptr27 = getelementptr inbounds i8, ptr %string.ptr6, i32 20
  store i8 108, ptr %string.char.ptr27, align 1
  %string.char.ptr28 = getelementptr inbounds i8, ptr %string.ptr6, i32 21
  store i8 97, ptr %string.char.ptr28, align 1
  %string.char.ptr29 = getelementptr inbounds i8, ptr %string.ptr6, i32 22
  store i8 99, ptr %string.char.ptr29, align 1
  %string.char.ptr30 = getelementptr inbounds i8, ptr %string.ptr6, i32 23
  store i8 101, ptr %string.char.ptr30, align 1
  %string.char.ptr31 = getelementptr inbounds i8, ptr %string.ptr6, i32 24
  store i8 101, ptr %string.char.ptr31, align 1
  %string.char.ptr32 = getelementptr inbounds i8, ptr %string.ptr6, i32 25
  store i8 32, ptr %string.char.ptr32, align 1
  %string.char.ptr33 = getelementptr inbounds i8, ptr %string.ptr6, i32 26
  store i8 97, ptr %string.char.ptr33, align 1
  %string.char.ptr34 = getelementptr inbounds i8, ptr %string.ptr6, i32 27
  store i8 114, ptr %string.char.ptr34, align 1
  %string.char.ptr35 = getelementptr inbounds i8, ptr %string.ptr6, i32 28
  store i8 103, ptr %string.char.ptr35, align 1
  %string.char.ptr36 = getelementptr inbounds i8, ptr %string.ptr6, i32 29
  store i8 117, ptr %string.char.ptr36, align 1
  %string.char.ptr37 = getelementptr inbounds i8, ptr %string.ptr6, i32 30
  store i8 109, ptr %string.char.ptr37, align 1
  %string.char.ptr38 = getelementptr inbounds i8, ptr %string.ptr6, i32 31
  store i8 101, ptr %string.char.ptr38, align 1
  %string.char.ptr39 = getelementptr inbounds i8, ptr %string.ptr6, i32 32
  store i8 110, ptr %string.char.ptr39, align 1
  %string.char.ptr40 = getelementptr inbounds i8, ptr %string.ptr6, i32 33
  store i8 116, ptr %string.char.ptr40, align 1
  %string.char.ptr41 = getelementptr inbounds i8, ptr %string.ptr6, i32 34
  store i8 32, ptr %string.char.ptr41, align 1
  %string.char.ptr42 = getelementptr inbounds i8, ptr %string.ptr6, i32 35
  store i8 105, ptr %string.char.ptr42, align 1
  %string.char.ptr43 = getelementptr inbounds i8, ptr %string.ptr6, i32 36
  store i8 110, ptr %string.char.ptr43, align 1
  %string.char.ptr44 = getelementptr inbounds i8, ptr %string.ptr6, i32 37
  store i8 32, ptr %string.char.ptr44, align 1
  %string.char.ptr45 = getelementptr inbounds i8, ptr %string.ptr6, i32 38
  store i8 99, ptr %string.char.ptr45, align 1
  %string.char.ptr46 = getelementptr inbounds i8, ptr %string.ptr6, i32 39
  store i8 97, ptr %string.char.ptr46, align 1
  %string.char.ptr47 = getelementptr inbounds i8, ptr %string.ptr6, i32 40
  store i8 108, ptr %string.char.ptr47, align 1
  %string.char.ptr48 = getelementptr inbounds i8, ptr %string.ptr6, i32 41
  store i8 108, ptr %string.char.ptr48, align 1
  %string.char.ptr49 = getelementptr inbounds i8, ptr %string.ptr6, i32 42
  store i8 32, ptr %string.char.ptr49, align 1
  %string.char.ptr50 = getelementptr inbounds i8, ptr %string.ptr6, i32 43
  store i8 116, ptr %string.char.ptr50, align 1
  %string.char.ptr51 = getelementptr inbounds i8, ptr %string.ptr6, i32 44
  store i8 111, ptr %string.char.ptr51, align 1
  %string.char.ptr52 = getelementptr inbounds i8, ptr %string.ptr6, i32 45
  store i8 32, ptr %string.char.ptr52, align 1
  %string.char.ptr53 = getelementptr inbounds i8, ptr %string.ptr6, i32 46
  store i8 115, ptr %string.char.ptr53, align 1
  %string.char.ptr54 = getelementptr inbounds i8, ptr %string.ptr6, i32 47
  store i8 116, ptr %string.char.ptr54, align 1
  %string.char.ptr55 = getelementptr inbounds i8, ptr %string.ptr6, i32 48
  store i8 114, ptr %string.char.ptr55, align 1
  %string.char.ptr56 = getelementptr inbounds i8, ptr %string.ptr6, i32 49
  store i8 105, ptr %string.char.ptr56, align 1
  %string.char.ptr57 = getelementptr inbounds i8, ptr %string.ptr6, i32 50
  store i8 110, ptr %string.char.ptr57, align 1
  %string.char.ptr58 = getelementptr inbounds i8, ptr %string.ptr6, i32 51
  store i8 103, ptr %string.char.ptr58, align 1
  %string.char.ptr59 = getelementptr inbounds i8, ptr %string.ptr6, i32 52
  store i8 115, ptr %string.char.ptr59, align 1
  %string.char.ptr60 = getelementptr inbounds i8, ptr %string.ptr6, i32 53
  store i8 46, ptr %string.char.ptr60, align 1
  %string.char.ptr61 = getelementptr inbounds i8, ptr %string.ptr6, i32 54
  store i8 114, ptr %string.char.ptr61, align 1
  %string.char.ptr62 = getelementptr inbounds i8, ptr %string.ptr6, i32 55
  store i8 101, ptr %string.char.ptr62, align 1
  %string.char.ptr63 = getelementptr inbounds i8, ptr %string.ptr6, i32 56
  store i8 112, ptr %string.char.ptr63, align 1
  %string.char.ptr64 = getelementptr inbounds i8, ptr %string.ptr6, i32 57
  store i8 108, ptr %string.char.ptr64, align 1
  %string.char.ptr65 = getelementptr inbounds i8, ptr %string.ptr6, i32 58
  store i8 97, ptr %string.char.ptr65, align 1
  %string.char.ptr66 = getelementptr inbounds i8, ptr %string.ptr6, i32 59
  store i8 99, ptr %string.char.ptr66, align 1
  %string.char.ptr67 = getelementptr inbounds i8, ptr %string.ptr6, i32 60
  store i8 101, ptr %string.char.ptr67, align 1
  %string.char.ptr68 = getelementptr inbounds i8, ptr %string.ptr6, i32 61
  store i8 40, ptr %string.char.ptr68, align 1
  %string.char.ptr69 = getelementptr inbounds i8, ptr %string.ptr6, i32 62
  store i8 41, ptr %string.char.ptr69, align 1
  %string.char.ptr70 = getelementptr inbounds i8, ptr %string.ptr6, i32 63
  store i8 32, ptr %string.char.ptr70, align 1
  %string.char.ptr71 = getelementptr inbounds i8, ptr %string.ptr6, i32 64
  store i8 105, ptr %string.char.ptr71, align 1
  %string.char.ptr72 = getelementptr inbounds i8, ptr %string.ptr6, i32 65
  store i8 115, ptr %string.char.ptr72, align 1
  %string.char.ptr73 = getelementptr inbounds i8, ptr %string.ptr6, i32 66
  store i8 32, ptr %string.char.ptr73, align 1
  %string.char.ptr74 = getelementptr inbounds i8, ptr %string.ptr6, i32 67
  store i8 101, ptr %string.char.ptr74, align 1
  %string.char.ptr75 = getelementptr inbounds i8, ptr %string.ptr6, i32 68
  store i8 109, ptr %string.char.ptr75, align 1
  %string.char.ptr76 = getelementptr inbounds i8, ptr %string.ptr6, i32 69
  store i8 112, ptr %string.char.ptr76, align 1
  %string.char.ptr77 = getelementptr inbounds i8, ptr %string.ptr6, i32 70
  store i8 116, ptr %string.char.ptr77, align 1
  %string.char.ptr78 = getelementptr inbounds i8, ptr %string.ptr6, i32 71
  store i8 121, ptr %string.char.ptr78, align 1
  %string.char.ptr79 = getelementptr inbounds i8, ptr %string.ptr6, i32 72
  store i8 0, ptr %string.char.ptr79, align 1
  %printresult = call i32 (ptr, ...) @printf(ptr @format.2, ptr %string.char.ptr7)
  %core80 = load ptr, ptr %core1, align 8
  ret ptr %core80

merge:                                            ; preds = %entry
  %i = alloca i32, align 4
  store i32 0, ptr %i, align 4
  %string.storage81 = alloca [1 x i8], align 1
  %string.ptr82 = getelementptr inbounds [1 x i8], ptr %string.storage81, i32 0, i32 0
  %string.char.ptr83 = getelementptr inbounds i8, ptr %string.ptr82, i32 0
  store i8 0, ptr %string.char.ptr83, align 1
  %coreSlice = alloca ptr, align 8
  store ptr %string.char.ptr83, ptr %coreSlice, align 8
  %replacee84 = load ptr, ptr %replacee2, align 8
  %calltmp85 = call i32 @strings.strLength(ptr %replacee84)
  %replaceeLength = alloca i32, align 4
  store i32 %calltmp85, ptr %replaceeLength, align 4
  br label %whileConditional

whileConditional:                                 ; preds = %merge94, %then110, %merge
  %i86 = load i32, ptr %i, align 4
  %core87 = load ptr, ptr %core1, align 8
  %calltmp88 = call i32 @strings.strLength(ptr %core87)
  %intLessTmp = icmp slt i32 %i86, %calltmp88
  br i1 %intLessTmp, label %whileBody, label %whileMerge

whileBody:                                        ; preds = %whileConditional
  %array.ptr = load ptr, ptr %core1, align 8
  %i89 = load i32, ptr %i, align 4
  %char.ptr = getelementptr inbounds i8, ptr %array.ptr, i32 %i89
  %element = load i8, ptr %char.ptr, align 1
  %array.ptr90 = load ptr, ptr %replacee2, align 8
  %char.ptr91 = getelementptr inbounds i8, ptr %array.ptr90, i32 0
  %element92 = load i8, ptr %char.ptr91, align 1
  %intEqualityTmp = icmp eq i8 %element, %element92
  br i1 %intEqualityTmp, label %then93, label %merge94

whileMerge:                                       ; preds = %whileConditional
  %core126 = load ptr, ptr %core1, align 8
  ret ptr %core126

then93:                                           ; preds = %whileBody
  %i95 = load i32, ptr %i, align 4
  %replaceeLength96 = load i32, ptr %replaceeLength, align 4
  %addtmp = add i32 %i95, %replaceeLength96
  %core97 = load ptr, ptr %core1, align 8
  %calltmp98 = call i32 @strings.strLength(ptr %core97)
  %intLessOrEqTmp = icmp sle i32 %addtmp, %calltmp98
  br i1 %intLessOrEqTmp, label %then99, label %merge100

merge94:                                          ; preds = %merge100, %whileBody
  %tempValOfVar124 = load i32, ptr %i, align 4
  %comaddtmp125 = add i32 %tempValOfVar124, 1
  store i32 %comaddtmp125, ptr %i, align 4
  br label %whileConditional

then99:                                           ; preds = %then93
  %array.ptr101 = load ptr, ptr %core1, align 8
  %i102 = load i32, ptr %i, align 4
  %i103 = load i32, ptr %i, align 4
  %replaceeLength104 = load i32, ptr %replaceeLength, align 4
  %addtmp105 = add i32 %i103, %replaceeLength104
  %calltmp106 = call ptr @slice.stringSliceGet(ptr %array.ptr101, i32 %i102, i32 %addtmp105)
  store ptr %calltmp106, ptr %coreSlice, align 8
  %coreSlice107 = load ptr, ptr %coreSlice, align 8
  %replacee108 = load ptr, ptr %replacee2, align 8
  %calltmp109 = call i1 @strings.comp(ptr %coreSlice107, ptr %replacee108)
  br i1 %calltmp109, label %then110, label %merge111

merge100:                                         ; preds = %merge111, %then93
  br label %merge94

then110:                                          ; preds = %then99
  %core112 = load ptr, ptr %core1, align 8
  %i113 = load i32, ptr %i, align 4
  %i114 = load i32, ptr %i, align 4
  %replaceeLength115 = load i32, ptr %replaceeLength, align 4
  %addtmp116 = add i32 %i114, %replaceeLength115
  %subtmp = sub i32 %addtmp116, 1
  %calltmp117 = call ptr @strings.deleteSlice(ptr %core112, i32 %i113, i32 %subtmp)
  store ptr %calltmp117, ptr %core1, align 8
  %core118 = load ptr, ptr %core1, align 8
  %replaced119 = load ptr, ptr %replaced3, align 8
  %i120 = load i32, ptr %i, align 4
  %calltmp121 = call ptr @strings.insert(ptr %core118, ptr %replaced119, i32 %i120)
  store ptr %calltmp121, ptr %core1, align 8
  %replaced122 = load ptr, ptr %replaced3, align 8
  %calltmp123 = call i32 @strings.strLength(ptr %replaced122)
  %tempValOfVar = load i32, ptr %i, align 4
  %comaddtmp = add i32 %tempValOfVar, %calltmp123
  store i32 %comaddtmp, ptr %i, align 4
  br label %whileConditional

merge111:                                         ; preds = %then99
  br label %merge100
}

define ptr @strings.deleteSlice(ptr %source, i32 %start, i32 %end) {
entry:
  %source1 = alloca ptr, align 8
  store ptr %source, ptr %source1, align 8
  %start2 = alloca i32, align 4
  store i32 %start, ptr %start2, align 4
  %end3 = alloca i32, align 4
  store i32 %end, ptr %end3, align 4
  %source4 = load ptr, ptr %source1, align 8
  %calltmp = call i32 @strings.strLength(ptr %source4)
  %lengthOfSource = alloca i32, align 4
  store i32 %calltmp, ptr %lengthOfSource, align 4
  %string.storage = alloca [1 x i8], align 1
  %string.ptr = getelementptr inbounds [1 x i8], ptr %string.storage, i32 0, i32 0
  %string.char.ptr = getelementptr inbounds i8, ptr %string.ptr, i32 0
  store i8 0, ptr %string.char.ptr, align 1
  %sourceHalf1 = alloca ptr, align 8
  store ptr %string.char.ptr, ptr %sourceHalf1, align 8
  %start5 = load i32, ptr %start2, align 4
  %intInEqualityTmp = icmp ne i32 %start5, 0
  br i1 %intInEqualityTmp, label %then, label %merge

then:                                             ; preds = %entry
  %array.ptr = load ptr, ptr %source1, align 8
  %start6 = load i32, ptr %start2, align 4
  %calltmp7 = call ptr @slice.stringSliceGet(ptr %array.ptr, i32 0, i32 %start6)
  store ptr %calltmp7, ptr %sourceHalf1, align 8
  br label %merge

merge:                                            ; preds = %then, %entry
  %array.ptr8 = load ptr, ptr %source1, align 8
  %end9 = load i32, ptr %end3, align 4
  %addtmp = add i32 %end9, 1
  %lengthOfSource10 = load i32, ptr %lengthOfSource, align 4
  %calltmp11 = call ptr @slice.stringSliceGet(ptr %array.ptr8, i32 %addtmp, i32 %lengthOfSource10)
  %sourceHalf2 = alloca ptr, align 8
  store ptr %calltmp11, ptr %sourceHalf2, align 8
  %sourceHalf112 = load ptr, ptr %sourceHalf1, align 8
  %sourceHalf213 = load ptr, ptr %sourceHalf2, align 8
  %calltmp14 = call ptr @strings.concat(ptr %sourceHalf112, ptr %sourceHalf213)
  ret ptr %calltmp14
}

define ptr @strings.insert(ptr %source, ptr %newString, i32 %index) {
entry:
  %source1 = alloca ptr, align 8
  store ptr %source, ptr %source1, align 8
  %newString2 = alloca ptr, align 8
  store ptr %newString, ptr %newString2, align 8
  %index3 = alloca i32, align 4
  store i32 %index, ptr %index3, align 4
  %source4 = load ptr, ptr %source1, align 8
  %calltmp = call i32 @strings.strLength(ptr %source4)
  %lengthOfSource = alloca i32, align 4
  store i32 %calltmp, ptr %lengthOfSource, align 4
  %array.ptr = load ptr, ptr %source1, align 8
  %index5 = load i32, ptr %index3, align 4
  %calltmp6 = call ptr @slice.stringSliceGet(ptr %array.ptr, i32 0, i32 %index5)
  %sourceHalf1 = alloca ptr, align 8
  store ptr %calltmp6, ptr %sourceHalf1, align 8
  %array.ptr7 = load ptr, ptr %source1, align 8
  %index8 = load i32, ptr %index3, align 4
  %lengthOfSource9 = load i32, ptr %lengthOfSource, align 4
  %calltmp10 = call ptr @slice.stringSliceGet(ptr %array.ptr7, i32 %index8, i32 %lengthOfSource9)
  %sourceHalf2 = alloca ptr, align 8
  store ptr %calltmp10, ptr %sourceHalf2, align 8
  %sourceHalf111 = load ptr, ptr %sourceHalf1, align 8
  %newString12 = load ptr, ptr %newString2, align 8
  %calltmp13 = call ptr @strings.concat(ptr %sourceHalf111, ptr %newString12)
  %sourceHalf214 = load ptr, ptr %sourceHalf2, align 8
  %calltmp15 = call ptr @strings.concat(ptr %calltmp13, ptr %sourceHalf214)
  %processed = alloca ptr, align 8
  store ptr %calltmp15, ptr %processed, align 8
  %processed16 = load ptr, ptr %processed, align 8
  ret ptr %processed16
}

define i32 @main() {
entry:
  %string.storage = alloca [12 x i8], align 1
  %string.ptr = getelementptr inbounds [12 x i8], ptr %string.storage, i32 0, i32 0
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
  store i8 32, ptr %string.char.ptr5, align 1
  %string.char.ptr6 = getelementptr inbounds i8, ptr %string.ptr, i32 6
  store i8 119, ptr %string.char.ptr6, align 1
  %string.char.ptr7 = getelementptr inbounds i8, ptr %string.ptr, i32 7
  store i8 111, ptr %string.char.ptr7, align 1
  %string.char.ptr8 = getelementptr inbounds i8, ptr %string.ptr, i32 8
  store i8 114, ptr %string.char.ptr8, align 1
  %string.char.ptr9 = getelementptr inbounds i8, ptr %string.ptr, i32 9
  store i8 108, ptr %string.char.ptr9, align 1
  %string.char.ptr10 = getelementptr inbounds i8, ptr %string.ptr, i32 10
  store i8 100, ptr %string.char.ptr10, align 1
  %string.char.ptr11 = getelementptr inbounds i8, ptr %string.ptr, i32 11
  store i8 0, ptr %string.char.ptr11, align 1
  %example = alloca ptr, align 8
  store ptr %string.char.ptr, ptr %example, align 8
  %array.ptr = load ptr, ptr %example, align 8
  %calltmp = call ptr @slice.stringSliceGet(ptr %array.ptr, i32 0, i32 5)
  %printresult = call i32 (ptr, ...) @printf(ptr @format.3, ptr %calltmp)
  %example2 = alloca i32, align 4
  store i32 0, ptr %example2, align 4
  %string.storage12 = alloca [1 x i8], align 1
  %string.ptr13 = getelementptr inbounds [1 x i8], ptr %string.storage12, i32 0, i32 0
  %string.char.ptr14 = getelementptr inbounds i8, ptr %string.ptr13, i32 0
  store i8 0, ptr %string.char.ptr14, align 1
  %example3 = alloca ptr, align 8
  store ptr %string.char.ptr14, ptr %example3, align 8
  %example215 = load i32, ptr %example2, align 4
  %printresult16 = call i32 (ptr, ...) @printf(ptr @format.4, i32 %example215)
  %example317 = load ptr, ptr %example3, align 8
  %printresult18 = call i32 (ptr, ...) @printf(ptr @format.5, ptr %example317)
  %example319 = load ptr, ptr %example3, align 8
  %calltmp20 = call i32 @strings.strLength(ptr %example319)
  %printresult21 = call i32 (ptr, ...) @printf(ptr @format.6, i32 %calltmp20)
  %string.storage22 = alloca [18 x i8], align 1
  %string.ptr23 = getelementptr inbounds [18 x i8], ptr %string.storage22, i32 0, i32 0
  %string.char.ptr24 = getelementptr inbounds i8, ptr %string.ptr23, i32 0
  store i8 104, ptr %string.char.ptr24, align 1
  %string.char.ptr25 = getelementptr inbounds i8, ptr %string.ptr23, i32 1
  store i8 101, ptr %string.char.ptr25, align 1
  %string.char.ptr26 = getelementptr inbounds i8, ptr %string.ptr23, i32 2
  store i8 108, ptr %string.char.ptr26, align 1
  %string.char.ptr27 = getelementptr inbounds i8, ptr %string.ptr23, i32 3
  store i8 108, ptr %string.char.ptr27, align 1
  %string.char.ptr28 = getelementptr inbounds i8, ptr %string.ptr23, i32 4
  store i8 111, ptr %string.char.ptr28, align 1
  %string.char.ptr29 = getelementptr inbounds i8, ptr %string.ptr23, i32 5
  store i8 32, ptr %string.char.ptr29, align 1
  %string.char.ptr30 = getelementptr inbounds i8, ptr %string.ptr23, i32 6
  store i8 119, ptr %string.char.ptr30, align 1
  %string.char.ptr31 = getelementptr inbounds i8, ptr %string.ptr23, i32 7
  store i8 111, ptr %string.char.ptr31, align 1
  %string.char.ptr32 = getelementptr inbounds i8, ptr %string.ptr23, i32 8
  store i8 114, ptr %string.char.ptr32, align 1
  %string.char.ptr33 = getelementptr inbounds i8, ptr %string.ptr23, i32 9
  store i8 108, ptr %string.char.ptr33, align 1
  %string.char.ptr34 = getelementptr inbounds i8, ptr %string.ptr23, i32 10
  store i8 100, ptr %string.char.ptr34, align 1
  %string.char.ptr35 = getelementptr inbounds i8, ptr %string.ptr23, i32 11
  store i8 32, ptr %string.char.ptr35, align 1
  %string.char.ptr36 = getelementptr inbounds i8, ptr %string.ptr23, i32 12
  store i8 104, ptr %string.char.ptr36, align 1
  %string.char.ptr37 = getelementptr inbounds i8, ptr %string.ptr23, i32 13
  store i8 101, ptr %string.char.ptr37, align 1
  %string.char.ptr38 = getelementptr inbounds i8, ptr %string.ptr23, i32 14
  store i8 108, ptr %string.char.ptr38, align 1
  %string.char.ptr39 = getelementptr inbounds i8, ptr %string.ptr23, i32 15
  store i8 108, ptr %string.char.ptr39, align 1
  %string.char.ptr40 = getelementptr inbounds i8, ptr %string.ptr23, i32 16
  store i8 111, ptr %string.char.ptr40, align 1
  %string.char.ptr41 = getelementptr inbounds i8, ptr %string.ptr23, i32 17
  store i8 0, ptr %string.char.ptr41, align 1
  store ptr %string.char.ptr24, ptr %example3, align 8
  %example342 = load ptr, ptr %example3, align 8
  %string.storage43 = alloca [6 x i8], align 1
  %string.ptr44 = getelementptr inbounds [6 x i8], ptr %string.storage43, i32 0, i32 0
  %string.char.ptr45 = getelementptr inbounds i8, ptr %string.ptr44, i32 0
  store i8 104, ptr %string.char.ptr45, align 1
  %string.char.ptr46 = getelementptr inbounds i8, ptr %string.ptr44, i32 1
  store i8 101, ptr %string.char.ptr46, align 1
  %string.char.ptr47 = getelementptr inbounds i8, ptr %string.ptr44, i32 2
  store i8 108, ptr %string.char.ptr47, align 1
  %string.char.ptr48 = getelementptr inbounds i8, ptr %string.ptr44, i32 3
  store i8 108, ptr %string.char.ptr48, align 1
  %string.char.ptr49 = getelementptr inbounds i8, ptr %string.ptr44, i32 4
  store i8 111, ptr %string.char.ptr49, align 1
  %string.char.ptr50 = getelementptr inbounds i8, ptr %string.ptr44, i32 5
  store i8 0, ptr %string.char.ptr50, align 1
  %string.storage51 = alloca [6 x i8], align 1
  %string.ptr52 = getelementptr inbounds [6 x i8], ptr %string.storage51, i32 0, i32 0
  %string.char.ptr53 = getelementptr inbounds i8, ptr %string.ptr52, i32 0
  store i8 98, ptr %string.char.ptr53, align 1
  %string.char.ptr54 = getelementptr inbounds i8, ptr %string.ptr52, i32 1
  store i8 97, ptr %string.char.ptr54, align 1
  %string.char.ptr55 = getelementptr inbounds i8, ptr %string.ptr52, i32 2
  store i8 108, ptr %string.char.ptr55, align 1
  %string.char.ptr56 = getelementptr inbounds i8, ptr %string.ptr52, i32 3
  store i8 108, ptr %string.char.ptr56, align 1
  %string.char.ptr57 = getelementptr inbounds i8, ptr %string.ptr52, i32 4
  store i8 115, ptr %string.char.ptr57, align 1
  %string.char.ptr58 = getelementptr inbounds i8, ptr %string.ptr52, i32 5
  store i8 0, ptr %string.char.ptr58, align 1
  %calltmp59 = call ptr @strings.replace(ptr %example342, ptr %string.char.ptr45, ptr %string.char.ptr53)
  %example4 = alloca ptr, align 8
  store ptr %calltmp59, ptr %example4, align 8
  %example460 = load ptr, ptr %example4, align 8
  %printresult61 = call i32 (ptr, ...) @printf(ptr @format.7, ptr %example460)
  ret i32 0
}
