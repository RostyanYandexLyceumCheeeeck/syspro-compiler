declare i64 @println_int(i64)

define i64 @reverse_num(i64 %p0) {
entry:
  %v0 = alloca i64, align 8
  %v1 = alloca i64, align 8
  %v2 = alloca i64, align 8
  %v3 = alloca i64, align 8
  %v4 = alloca i64, align 8
  store i64 %p0, ptr %v0, align 8
  %t0 = load i64, ptr %v0, align 8
  store i64 %t0, ptr %v1, align 8
  store i64 1, ptr %v2, align 8
  %t1 = load i64, ptr %v1, align 8
  %t2 = icmp slt i64 %t1, 0
  %t3 = zext i1 %t2 to i64
  %t4 = icmp ne i64 %t3, 0
  br i1 %t4, label %L0_if_then, label %L1_if_end

L0_if_then:
  %t5 = sub i64 0, 1
  store i64 %t5, ptr %v2, align 8
  %t6 = load i64, ptr %v1, align 8
  %t7 = sub i64 0, %t6
  store i64 %t7, ptr %v1, align 8
  br label %L1_if_end

L1_if_end:
  store i64 0, ptr %v3, align 8
  br label %L2_while_cond

L2_while_cond:
  %t8 = load i64, ptr %v1, align 8
  %t9 = icmp sgt i64 %t8, 0
  %t10 = zext i1 %t9 to i64
  %t11 = icmp ne i64 %t10, 0
  br i1 %t11, label %L3_while_body, label %L4_while_end

L3_while_body:
  %t12 = load i64, ptr %v1, align 8
  %t13 = load i64, ptr %v1, align 8
  %t14 = sdiv i64 %t13, 10
  %t15 = mul i64 %t14, 10
  %t16 = sub i64 %t12, %t15
  store i64 %t16, ptr %v4, align 8
  %t17 = load i64, ptr %v3, align 8
  %t18 = mul i64 %t17, 10
  %t19 = load i64, ptr %v4, align 8
  %t20 = add i64 %t18, %t19
  store i64 %t20, ptr %v3, align 8
  %t21 = load i64, ptr %v1, align 8
  %t22 = sdiv i64 %t21, 10
  store i64 %t22, ptr %v1, align 8
  br label %L2_while_cond

L4_while_end:
  %t23 = load i64, ptr %v3, align 8
  %t24 = load i64, ptr %v2, align 8
  %t25 = mul i64 %t23, %t24
  ret i64 %t25
}

define i64 @main() {
entry:
  %t0 = call i64 @reverse_num(i64 12345)
  %t1 = call i64 @println_int(i64 %t0)
  %t2 = call i64 @reverse_num(i64 1200)
  %t3 = call i64 @println_int(i64 %t2)
  %t4 = call i64 @reverse_num(i64 0)
  %t5 = call i64 @println_int(i64 %t4)
  %t6 = sub i64 0, 987
  %t7 = call i64 @reverse_num(i64 %t6)
  %t8 = call i64 @println_int(i64 %t7)
  ret i64 0
}
