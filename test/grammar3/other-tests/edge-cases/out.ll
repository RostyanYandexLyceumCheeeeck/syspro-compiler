declare i64 @println_int(i64)

define i64 @main() {
entry:
  %v0 = alloca i64, align 8
  %v1 = alloca i64, align 8
  %v2 = alloca i64, align 8
  %v3 = alloca i64, align 8
  %v4 = alloca i64, align 8
  store i64 0, ptr %v0, align 8
  %t0 = load i64, ptr %v0, align 8
  %t1 = icmp ne i64 %t0, 0
  %t2 = zext i1 %t1 to i64
  %t3 = icmp ne i64 %t2, 0
  br i1 %t3, label %L0_and_rhs, label %L1_and_end

L0_and_rhs:
  %t4 = load i64, ptr %v0, align 8
  %t5 = sdiv i64 10, %t4
  %t6 = icmp eq i64 %t5, 1
  %t7 = zext i1 %t6 to i64
  %t8 = icmp ne i64 %t7, 0
  br label %L1_and_end

L1_and_end:
  %t9 = phi i1 [ false, %entry ], [ %t8, %L0_and_rhs ]
  %t10 = zext i1 %t9 to i64
  store i64 %t10, ptr %v1, align 8
  %t11 = load i64, ptr %v0, align 8
  %t12 = icmp eq i64 %t11, 0
  %t13 = zext i1 %t12 to i64
  %t14 = icmp ne i64 %t13, 0
  br i1 %t14, label %L3_or_end, label %L2_or_rhs

L2_or_rhs:
  %t15 = load i64, ptr %v0, align 8
  %t16 = sdiv i64 10, %t15
  %t17 = icmp eq i64 %t16, 1
  %t18 = zext i1 %t17 to i64
  %t19 = icmp ne i64 %t18, 0
  br label %L3_or_end

L3_or_end:
  %t20 = phi i1 [ true, %L1_and_end ], [ %t19, %L2_or_rhs ]
  %t21 = zext i1 %t20 to i64
  store i64 %t21, ptr %v2, align 8
  %t22 = load i64, ptr %v1, align 8
  %t23 = call i64 @println_int(i64 %t22)
  %t24 = load i64, ptr %v2, align 8
  %t25 = call i64 @println_int(i64 %t24)
  %t26 = call i64 @sum_skip_div3(i64 10)
  %t27 = call i64 @println_int(i64 %t26)
  store i64 10, ptr %v3, align 8
  store i64 20, ptr %v4, align 8
  %t28 = load i64, ptr %v4, align 8
  %t29 = add i64 %t28, 5
  store i64 %t29, ptr %v4, align 8
  %t30 = load i64, ptr %v4, align 8
  %t31 = call i64 @println_int(i64 %t30)
  %t32 = load i64, ptr %v3, align 8
  %t33 = call i64 @println_int(i64 %t32)
  ret i64 0
}

define i64 @sum_skip_div3(i64 %p0) {
entry:
  %v0 = alloca i64, align 8
  %v1 = alloca i64, align 8
  %v2 = alloca i64, align 8
  store i64 %p0, ptr %v0, align 8
  store i64 0, ptr %v1, align 8
  store i64 0, ptr %v2, align 8
  br label %L0_while_cond

L0_while_cond:
  %t0 = load i64, ptr %v1, align 8
  %t1 = load i64, ptr %v0, align 8
  %t2 = icmp slt i64 %t0, %t1
  %t3 = zext i1 %t2 to i64
  %t4 = icmp ne i64 %t3, 0
  br i1 %t4, label %L1_while_body, label %L2_while_end

L1_while_body:
  %t5 = load i64, ptr %v1, align 8
  %t6 = add i64 %t5, 1
  store i64 %t6, ptr %v1, align 8
  %t7 = load i64, ptr %v1, align 8
  %t8 = load i64, ptr %v1, align 8
  %t9 = sdiv i64 %t8, 3
  %t10 = mul i64 %t9, 3
  %t11 = sub i64 %t7, %t10
  %t12 = icmp eq i64 %t11, 0
  %t13 = zext i1 %t12 to i64
  %t14 = icmp ne i64 %t13, 0
  br i1 %t14, label %L3_if_then, label %L4_if_end

L3_if_then:
  br label %L0_while_cond

L4_if_end:
  %t15 = load i64, ptr %v2, align 8
  %t16 = load i64, ptr %v1, align 8
  %t17 = add i64 %t15, %t16
  store i64 %t17, ptr %v2, align 8
  br label %L0_while_cond

L2_while_end:
  %t18 = load i64, ptr %v2, align 8
  ret i64 %t18
}
