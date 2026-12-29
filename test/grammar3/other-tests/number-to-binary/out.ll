declare i64 @print_int(i64)
declare i64 @println_int(i64)
declare i64 @println()

define i64 @print_bin_rec(i64 %p0) {
entry:
  %v0 = alloca i64, align 8
  store i64 %p0, ptr %v0, align 8
  %t0 = load i64, ptr %v0, align 8
  %t1 = icmp sgt i64 %t0, 1
  %t2 = zext i1 %t1 to i64
  %t3 = icmp ne i64 %t2, 0
  br i1 %t3, label %L0_if_then, label %L1_if_end

L0_if_then:
  %t4 = load i64, ptr %v0, align 8
  %t5 = sdiv i64 %t4, 2
  %t6 = call i64 @print_bin_rec(i64 %t5)
  br label %L1_if_end

L1_if_end:
  %t7 = load i64, ptr %v0, align 8
  %t8 = load i64, ptr %v0, align 8
  %t9 = sdiv i64 %t8, 2
  %t10 = mul i64 %t9, 2
  %t11 = sub i64 %t7, %t10
  %t12 = call i64 @print_int(i64 %t11)
  ret i64 0
}

define i64 @print_binary(i64 %p0) {
entry:
  %v0 = alloca i64, align 8
  store i64 %p0, ptr %v0, align 8
  %t0 = load i64, ptr %v0, align 8
  %t1 = icmp eq i64 %t0, 0
  %t2 = zext i1 %t1 to i64
  %t3 = icmp ne i64 %t2, 0
  br i1 %t3, label %L0_if_then, label %L1_if_end

L0_if_then:
  %t4 = call i64 @println_int(i64 0)
  ret i64 0

L1_if_end:
  %t5 = load i64, ptr %v0, align 8
  %t6 = call i64 @print_bin_rec(i64 %t5)
  %t7 = call i64 @println()
  ret i64 0
}

define i64 @main() {
entry:
  %t0 = call i64 @print_binary(i64 0)
  %t1 = call i64 @print_binary(i64 1)
  %t2 = call i64 @print_binary(i64 13)
  %t3 = call i64 @print_binary(i64 42)
  %t4 = call i64 @print_binary(i64 255)
  ret i64 0
}
