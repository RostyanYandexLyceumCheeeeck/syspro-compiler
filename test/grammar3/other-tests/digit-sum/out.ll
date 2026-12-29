declare i64 @println_int(i64)

define i64 @digit_sum(i64 %p0) {
entry:
  %v0 = alloca i64, align 8
  %v1 = alloca i64, align 8
  %v2 = alloca i64, align 8
  store i64 %p0, ptr %v0, align 8
  %t0 = load i64, ptr %v0, align 8
  store i64 %t0, ptr %v1, align 8
  %t1 = load i64, ptr %v1, align 8
  %t2 = icmp slt i64 %t1, 0
  %t3 = zext i1 %t2 to i64
  %t4 = icmp ne i64 %t3, 0
  br i1 %t4, label %L0_if_then, label %L1_if_end

L0_if_then:
  %t5 = load i64, ptr %v1, align 8
  %t6 = sub i64 0, %t5
  store i64 %t6, ptr %v1, align 8
  br label %L1_if_end

L1_if_end:
  store i64 0, ptr %v2, align 8
  br label %L2_while_cond

L2_while_cond:
  %t7 = load i64, ptr %v1, align 8
  %t8 = icmp sgt i64 %t7, 0
  %t9 = zext i1 %t8 to i64
  %t10 = icmp ne i64 %t9, 0
  br i1 %t10, label %L3_while_body, label %L4_while_end

L3_while_body:
  %t11 = load i64, ptr %v2, align 8
  %t12 = load i64, ptr %v1, align 8
  %t13 = load i64, ptr %v1, align 8
  %t14 = sdiv i64 %t13, 10
  %t15 = mul i64 %t14, 10
  %t16 = sub i64 %t12, %t15
  %t17 = add i64 %t11, %t16
  store i64 %t17, ptr %v2, align 8
  %t18 = load i64, ptr %v1, align 8
  %t19 = sdiv i64 %t18, 10
  store i64 %t19, ptr %v1, align 8
  br label %L2_while_cond

L4_while_end:
  %t20 = load i64, ptr %v2, align 8
  ret i64 %t20
}

define i64 @main() {
entry:
  %t0 = call i64 @digit_sum(i64 0)
  %t1 = call i64 @println_int(i64 %t0)
  %t2 = call i64 @digit_sum(i64 12345)
  %t3 = call i64 @println_int(i64 %t2)
  %t4 = call i64 @digit_sum(i64 999999)
  %t5 = call i64 @println_int(i64 %t4)
  %t6 = sub i64 0, 407
  %t7 = call i64 @digit_sum(i64 %t6)
  %t8 = call i64 @println_int(i64 %t7)
  ret i64 0
}
