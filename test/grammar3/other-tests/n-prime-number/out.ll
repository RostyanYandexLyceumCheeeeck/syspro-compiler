declare i64 @println_int(i64)

define i64 @mod(i64 %p0, i64 %p1) {
entry:
  %v0 = alloca i64, align 8
  %v1 = alloca i64, align 8
  store i64 %p0, ptr %v0, align 8
  store i64 %p1, ptr %v1, align 8
  %t0 = load i64, ptr %v0, align 8
  %t1 = load i64, ptr %v0, align 8
  %t2 = load i64, ptr %v1, align 8
  %t3 = sdiv i64 %t1, %t2
  %t4 = load i64, ptr %v1, align 8
  %t5 = mul i64 %t3, %t4
  %t6 = sub i64 %t0, %t5
  ret i64 %t6
}

define i64 @is_prime(i64 %p0) {
entry:
  %v0 = alloca i64, align 8
  %v1 = alloca i64, align 8
  store i64 %p0, ptr %v0, align 8
  %t0 = load i64, ptr %v0, align 8
  %t1 = icmp slt i64 %t0, 2
  %t2 = zext i1 %t1 to i64
  %t3 = icmp ne i64 %t2, 0
  br i1 %t3, label %L0_if_then, label %L1_if_end

L0_if_then:
  ret i64 0

L1_if_end:
  store i64 2, ptr %v1, align 8
  br label %L2_while_cond

L2_while_cond:
  %t4 = load i64, ptr %v1, align 8
  %t5 = load i64, ptr %v1, align 8
  %t6 = mul i64 %t4, %t5
  %t7 = load i64, ptr %v0, align 8
  %t8 = icmp sle i64 %t6, %t7
  %t9 = zext i1 %t8 to i64
  %t10 = icmp ne i64 %t9, 0
  br i1 %t10, label %L3_while_body, label %L4_while_end

L3_while_body:
  %t11 = load i64, ptr %v0, align 8
  %t12 = load i64, ptr %v1, align 8
  %t13 = call i64 @mod(i64 %t11, i64 %t12)
  %t14 = icmp eq i64 %t13, 0
  %t15 = zext i1 %t14 to i64
  %t16 = icmp ne i64 %t15, 0
  br i1 %t16, label %L5_if_then, label %L6_if_end

L5_if_then:
  ret i64 0

L6_if_end:
  %t17 = load i64, ptr %v1, align 8
  %t18 = add i64 %t17, 1
  store i64 %t18, ptr %v1, align 8
  br label %L2_while_cond

L4_while_end:
  ret i64 1
}

define i64 @nth_prime(i64 %p0) {
entry:
  %v0 = alloca i64, align 8
  %v1 = alloca i64, align 8
  %v2 = alloca i64, align 8
  store i64 %p0, ptr %v0, align 8
  store i64 0, ptr %v1, align 8
  store i64 1, ptr %v2, align 8
  br label %L0_while_cond

L0_while_cond:
  %t0 = load i64, ptr %v1, align 8
  %t1 = load i64, ptr %v0, align 8
  %t2 = icmp slt i64 %t0, %t1
  %t3 = zext i1 %t2 to i64
  %t4 = icmp ne i64 %t3, 0
  br i1 %t4, label %L1_while_body, label %L2_while_end

L1_while_body:
  %t5 = load i64, ptr %v2, align 8
  %t6 = add i64 %t5, 1
  store i64 %t6, ptr %v2, align 8
  %t7 = load i64, ptr %v2, align 8
  %t8 = call i64 @is_prime(i64 %t7)
  %t9 = icmp ne i64 %t8, 0
  br i1 %t9, label %L3_if_then, label %L4_if_end

L3_if_then:
  %t10 = load i64, ptr %v1, align 8
  %t11 = add i64 %t10, 1
  store i64 %t11, ptr %v1, align 8
  br label %L4_if_end

L4_if_end:
  br label %L0_while_cond

L2_while_end:
  %t12 = load i64, ptr %v2, align 8
  ret i64 %t12
}

define i64 @main() {
entry:
  %t0 = call i64 @nth_prime(i64 1)
  %t1 = call i64 @println_int(i64 %t0)
  %t2 = call i64 @nth_prime(i64 10)
  %t3 = call i64 @println_int(i64 %t2)
  %t4 = call i64 @nth_prime(i64 25)
  %t5 = call i64 @println_int(i64 %t4)
  %t6 = call i64 @nth_prime(i64 100)
  %t7 = call i64 @println_int(i64 %t6)
  ret i64 0
}
