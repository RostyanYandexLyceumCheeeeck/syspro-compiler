#include <iostream>
#include <fstream>

#include <CodeGen.hpp>

namespace {

IdentPtr identFromJson(const nlohmann::json& j) {
    return std::make_unique<IdentifierExpr>(
        j.value("name", std::string{}),
        j.value("line", size_t{1}),
        j.value("column", size_t{1})
    );
}

ExprPtr exprFromJson(const nlohmann::json& j) {
    std::string kind = j.value("kind", "");
    size_t line = j.value("line", size_t{1});
    size_t col = j.value("column", size_t{1});
    const auto& elems = (j.contains("elems") && j["elems"].is_array())
                            ? j["elems"]
                            : nlohmann::json::array();

    if (kind == "IntLiteral") {
        return std::make_unique<IntegerLiteralExpr>(j.value("value", int64_t{0}), line, col);
    }
    if (kind == "BoolLiteral") {
        return std::make_unique<BoolLiteralExpr>(j.value("value", false), line, col);
    }
    if (kind == "Ident") {
        return identFromJson(j);
    }
    if (kind == "Unary" && !elems.empty()) {
        return std::make_unique<UnaryExpr>(
            j.value("op", std::string{}), exprFromJson(elems[0]), line, col
        );
    }
    if (kind == "BinOp" && elems.size() >= 2) {
        return std::make_unique<BinaryExpr>(
            j.value("op", std::string{}), exprFromJson(elems[0]), exprFromJson(elems[1]), line, col
        );
    }
    if (kind == "Call" && !elems.empty()) {
        ExprPtr callee = exprFromJson(elems[0]);
        std::vector<ExprPtr> args;
        for (size_t i = 1; i < elems.size(); ++i) {
            args.push_back(exprFromJson(elems[i]));
        }
        return std::make_unique<CallExpr>(std::move(callee), std::move(args), line, col);
    }

    return std::make_unique<ErrorExpr>(line, col);
}

StmtPtr stmtFromJson(const nlohmann::json& j);

std::unique_ptr<BlockStmt> blockFromJson(const nlohmann::json& j) {
    size_t line = j.value("line", size_t{1});
    size_t col = j.value("column", size_t{1});
    std::vector<StmtPtr> stmts;

    if (j.contains("elems") && j["elems"].is_array()) {
        for (const auto& el : j["elems"]) {
            if (auto s = stmtFromJson(el)) {
                stmts.push_back(std::move(s));
            }
        }
    }
    return std::make_unique<BlockStmt>(std::move(stmts), line, col);
}

StmtPtr stmtFromJson(const nlohmann::json& j) {
    std::string kind = j.value("kind", "");
    size_t line = j.value("line", size_t{1});
    size_t col = j.value("column", size_t{1});
    const auto& elems = j.contains("elems") && j["elems"].is_array()
                            ? j["elems"]
                            : nlohmann::json::array();

    if (kind == "Block") {
        return blockFromJson(j);
    }
    if (kind == "Return" && !elems.empty()) {
        return std::make_unique<ReturnStmt>(exprFromJson(elems[0]), line, col);
    }
    if (kind == "Declare" && elems.size() >= 2) {
        bool isMutable = (j.value("mut", std::string{"val"}) == "var");
        return std::make_unique<DeclStmt>(
            isMutable, identFromJson(elems[0]), exprFromJson(elems[1]), line, col
        );
    }
    if (kind == "Assign" && elems.size() >= 2) {
        return std::make_unique<AssignStmt>(
            identFromJson(elems[0]), exprFromJson(elems[1]), line, col
        );
    }
    if (kind == "If" && elems.size() >= 2) {
        StmtPtr elseBranch = elems.size() >= 3 ? stmtFromJson(elems[2]) : nullptr;
        return std::make_unique<IfStmt>(
            exprFromJson(elems[0]), stmtFromJson(elems[1]), std::move(elseBranch), line, col
        );
    }
    if (kind == "While" && elems.size() >= 2) {
        return std::make_unique<WhileStmt>(
            exprFromJson(elems[0]), stmtFromJson(elems[1]), line, col
        );
    }
    if (kind == "Break") {
        return std::make_unique<BreakStmt>(line, col);
    }
    if (kind == "Continue") {
        return std::make_unique<ContinueStmt>(line, col);
    }
    if (kind == "Error") {
        return std::make_unique<ErrorStmt>(line, col);
    }

    return std::make_unique<ExprStmt>(exprFromJson(j), line, col);
}

} // namespace

CodeGen::CodeGen(std::string grammar): grammar_(std::move(grammar)) {}

std::unique_ptr<Program> CodeGen::loadAstFromJson(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) { return nullptr; }

    nlohmann::json j;
    file >> j;

    if (j.value("kind", "") != "Program") { return nullptr; }

    std::vector<AstNodePtr> body;
    if (j.contains("elems") && j["elems"].is_array()) {
        for (const auto& el : j["elems"]) {
            std::string kind = el.value("kind", "");
            size_t line = el.value("line", size_t{1});
            size_t col = el.value("column", size_t{1});
            const auto& elems = el.contains("elems") && el["elems"].is_array()
                                    ? el["elems"]
                                    : nlohmann::json::array();

            if (kind == "ExternDecl" && !elems.empty()) {
                IdentPtr name = identFromJson(elems[0]);
                std::vector<IdentPtr> params;
                for (size_t i = 1; i < elems.size(); ++i) {
                    params.push_back(identFromJson(elems[i]));
                }
                
                body.push_back(std::make_unique<ExternDecl>(
                    std::move(name), std::move(params), line, col
                ));
            
            } else if (kind == "FuncDecl" && elems.size() >= 2) {
                IdentPtr name = identFromJson(elems[0]);
                std::vector<IdentPtr> params;
                for (size_t i = 1; i + 1 < elems.size(); ++i) {
                    params.push_back(identFromJson(elems[i]));
                }
            
                auto fnBody = blockFromJson(elems.back());
                body.push_back(std::make_unique<FuncDecl>(
                    std::move(name), std::move(params), std::move(fnBody), line, col
                ));
            
            } else { body.push_back(stmtFromJson(el)); }
        }
    }

    return std::make_unique<Program>(
        std::move(body),
        j.value("line", size_t{1}),
        j.value("column", size_t{1})
    );
}


void CodeGen::reportError(const AstNode* node, std::string_view msg) {
    hasError_ = true;
    if (node) {
        std::cerr << "Codegen error at line " << node->getLine()
                  << ", column " << node->getColumn() << ": " << msg << "\n";
    } else {
        std::cerr << "Codegen error: " << msg << "\n";
    }
}

std::string CodeGen::nextReg() {
    return "%t" + std::to_string(regCounter_++);
}

std::string CodeGen::nextVarReg() {
    return "%v" + std::to_string(varCounter_++);
}

std::string CodeGen::nextLabel(std::string_view hint) {
    return "L" + std::to_string(labelCounter_++) + "_" + std::string(hint);
}

void CodeGen::pushScope() {
    scopes_.emplace_back();
}

void CodeGen::popScope() {
    if (!scopes_.empty()) { scopes_.pop_back(); }
}

const CodeGen::VarInfo* CodeGen::lookupVar(const std::string& name) const {
    for (auto it = scopes_.rbegin(); it != scopes_.rend(); ++it) {
        auto found = it->find(name);
        if (found != it->end()) { return &found->second; }
    }
    return nullptr;
}

void CodeGen::emit(std::string_view inst) {
    if (blockTerminated_) { return; }
    funcBody_ += "  ";
    funcBody_ += inst;
    funcBody_ += '\n';

    if (inst.starts_with("br ") || inst.starts_with("ret ")) { blockTerminated_ = true; }
}

void CodeGen::emitAlloca(std::string_view reg) {
    funcAllocas_ += "  ";
    funcAllocas_ += reg;
    funcAllocas_ += " = alloca i64, align 8\n";
}

void CodeGen::emitBrIfOpen(std::string_view target) {
    if (!blockTerminated_) { emit("br label %" + std::string(target)); }
}

void CodeGen::startBlock(std::string_view label) {
    funcBody_ += '\n';
    funcBody_ += label;
    funcBody_ += ":\n";
    currentLabel_ = std::string(label);
    blockTerminated_ = false;
}

void CodeGen::collectFunctions(const Program& program) {
    for (const auto& node : program.getBody()) {
        if (const auto* ext = dynamic_cast<const ExternDecl*>(node.get())) {
            if (!functions_.emplace(ext->getName(), ext->getParams().size()).second) {
                reportError(ext, "Duplicate function declaration: " + ext->getName());
            }

        } else if (const auto* fn = dynamic_cast<const FuncDecl*>(node.get())) {
            if (!functions_.emplace(fn->getName(), fn->getParams().size()).second) {
                reportError(fn, "Duplicate function definition: " + fn->getName());
            }
        }
    }
}

std::string CodeGen::generate(const Program& program) {
    moduleIr_.clear();
    functions_.clear();
    scopes_.clear();
    loopStack_.clear();
    hasError_ = false;

    collectFunctions(program);

    bool hasMain = false;
    std::vector<const Statement*> topLevelStmts;

    for (const auto& node : program.getBody()) {
        if (const auto* ext = dynamic_cast<const ExternDecl*>(node.get())) {
            genExternDecl(ext);

        } else if (const auto* fn = dynamic_cast<const FuncDecl*>(node.get())) {
            if (fn->getName() == "main") { hasMain = true; }
            genFuncDecl(fn);

        } else if (const auto* stmt = dynamic_cast<const Statement*>(node.get())) {
            if (grammar_ >= "3") {
                reportError(stmt, "Top-level statements are not allowed in grammar 3");
            } else {
                topLevelStmts.push_back(stmt);
            }

        } else {
            reportError(node.get(), "Unsupported top-level AST node");
        }
    }

    if (grammar_ >= "3") {
        if (!hasMain) {
            reportError(&program, "A 'main' function must be explicitly defined");
        }
    } else if (!topLevelStmts.empty()) {
        genTopLevelMain(topLevelStmts, program);
    } else if (!hasMain) {
        reportError(&program, "Program must contain at least one statement");
    }

    return moduleIr_;
}
void CodeGen::genExternDecl(const ExternDecl* decl) {
    moduleIr_ += "declare i64 @" + decl->getName() + "(";
    for (size_t i = 0; i < decl->getParams().size(); ++i) {
        if (i > 0) { moduleIr_ += ", "; }
        
        moduleIr_ += "i64";
    }
    moduleIr_ += ")\n";
}

void CodeGen::genFuncDecl(const FuncDecl* decl) {
    funcAllocas_.clear();
    funcBody_.clear();
    regCounter_ = 0;
    varCounter_ = 0;
    labelCounter_ = 0;
    currentLabel_ = "entry";
    blockTerminated_ = false;
    scopes_.clear();
    loopStack_.clear();

    pushScope();

    std::string header = "\ndefine i64 @" + decl->getName() + "(";
    const auto& params = decl->getParams();
    for (size_t i = 0; i < params.size(); ++i) {
        if (i > 0) { header += ", "; }
        
        std::string paramReg = "%p" + std::to_string(i);
        header += "i64 " + paramReg;

        std::string slot = nextVarReg();
        emitAlloca(slot);
        emit("store i64 " + paramReg + ", ptr " + slot + ", align 8");
        scopes_.back()[params[i]->getName()] = VarInfo{slot, true};
    }

    header += ") {\nentry:\n";
    if (decl->getBody()) { genBlock(decl->getBody()); }

    popScope();

    if (!blockTerminated_) {
        reportError(decl, "Function '" + decl->getName() + "' may exit without return");
        emit("ret i64 0");
    }

    moduleIr_ += header + funcAllocas_ + funcBody_ + "}\n";
}

void CodeGen::genTopLevelMain(const std::vector<const Statement*>& stmts, const Program& program) {
    funcAllocas_.clear();
    funcBody_.clear();
    regCounter_ = 0;
    varCounter_ = 0;
    labelCounter_ = 0;
    currentLabel_ = "entry";
    blockTerminated_ = false;
    scopes_.clear();
    loopStack_.clear();

    pushScope();
    for (const Statement* stmt : stmts) {
        if (blockTerminated_) { break; }
        genStmt(stmt);
    }
    popScope();

    if (!blockTerminated_) {
        reportError(&program, "Program may exit without return");
        emit("ret i64 0");
    }

    moduleIr_ += "\ndefine i64 @main() {\nentry:\n" + funcAllocas_ + funcBody_ + "}\n";
}

void CodeGen::genStmt(const Statement* stmt) {
    if (!stmt || blockTerminated_) { return; }

    if (const auto* s = dynamic_cast<const BlockStmt*>(stmt)) {
        genBlock(s);
    } else if (const auto* s = dynamic_cast<const DeclStmt*>(stmt)) {
        genDecl(s);
    } else if (const auto* s = dynamic_cast<const AssignStmt*>(stmt)) {
        genAssign(s);
    } else if (const auto* s = dynamic_cast<const ReturnStmt*>(stmt)) {
        genReturn(s);
    } else if (const auto* s = dynamic_cast<const ExprStmt*>(stmt)) {
        genExpr(s->getExpr());
    } else if (const auto* s = dynamic_cast<const IfStmt*>(stmt)) {
        genIf(s);
    } else if (const auto* s = dynamic_cast<const WhileStmt*>(stmt)) {
        genWhile(s);
    
    } else if (dynamic_cast<const BreakStmt*>(stmt)) {
        if (loopStack_.empty()) {
            reportError(stmt, "'break' outside of loop");
            return;
        }
        emit("br label %" + loopStack_.back().endLabel);
    
    } else if (dynamic_cast<const ContinueStmt*>(stmt)) {
        if (loopStack_.empty()) {
            reportError(stmt, "'continue' outside of loop");
            return;
        }
        emit("br label %" + loopStack_.back().condLabel);
    
    } else {
        reportError(stmt, "Invalid or unsupported statement");
    }
}

void CodeGen::genBlock(const BlockStmt* block) {
    pushScope();
    for (const auto& stmt : block->getStatements()) {
        if (blockTerminated_) { break; }
        genStmt(stmt.get());
    }
    popScope();
}

void CodeGen::genDecl(const DeclStmt* stmt) {
    std::string initVal = genExpr(stmt->getInit());
    std::string slot = nextVarReg();
    emitAlloca(slot);
    emit("store i64 " + initVal + ", ptr " + slot + ", align 8");

    scopes_.back()[stmt->getName()] = VarInfo{slot, stmt->isMutable()};
}

void CodeGen::genAssign(const AssignStmt* stmt) {
    const VarInfo* var = lookupVar(stmt->getName());
    if (!var) {
        reportError(stmt, "Assignment to undeclared variable '" + stmt->getName() + "'");
        return;
    }

    if (!var->isMutable) {
        reportError(stmt, "Cannot assign to immutable 'val' variable '" + stmt->getName() + "'");
        return;
    }

    std::string val = genExpr(stmt->getValue());
    emit("store i64 " + val + ", ptr " + var->ptrReg + ", align 8");
}

void CodeGen::genReturn(const ReturnStmt* stmt) {
    std::string val = genExpr(stmt->getExpr());
    emit("ret i64 " + val);
}

void CodeGen::genIf(const IfStmt* stmt) {
    std::string condI1 = toBoolI1(genExpr(stmt->getCondition()));

    std::string thenLabel = nextLabel("if_then");
    std::string endLabel = nextLabel("if_end");

    if (stmt->getElseBranch()) {
        std::string elseLabel = nextLabel("if_else");
        emit("br i1 " + condI1 + ", label %" + thenLabel + ", label %" + elseLabel);

        startBlock(thenLabel);
        genStmt(stmt->getThenBranch());
        bool thenTerminated = blockTerminated_;
        emitBrIfOpen(endLabel);

        startBlock(elseLabel);
        genStmt(stmt->getElseBranch());
        bool elseTerminated = blockTerminated_;
        emitBrIfOpen(endLabel);

        if (thenTerminated && elseTerminated) {
            blockTerminated_ = true;
            return;
        }

        startBlock(endLabel);
    } else {
        emit("br i1 " + condI1 + ", label %" + thenLabel + ", label %" + endLabel);

        startBlock(thenLabel);
        genStmt(stmt->getThenBranch());
        emitBrIfOpen(endLabel);

        startBlock(endLabel);
    }
}

void CodeGen::genWhile(const WhileStmt* stmt) {
    std::string condLabel = nextLabel("while_cond");
    std::string bodyLabel = nextLabel("while_body");
    std::string endLabel = nextLabel("while_end");

    emitBrIfOpen(condLabel);
    startBlock(condLabel);

    std::string condI1 = toBoolI1(genExpr(stmt->getCondition()));
    emit("br i1 " + condI1 + ", label %" + bodyLabel + ", label %" + endLabel);

    loopStack_.push_back(LoopLabels{condLabel, endLabel});
    startBlock(bodyLabel);
    genStmt(stmt->getBody());
    emitBrIfOpen(condLabel);
    loopStack_.pop_back();

    startBlock(endLabel);
}

std::string CodeGen::toBoolI1(const std::string& i64Val) {
    std::string res = nextReg();
    emit(res + " = icmp ne i64 " + i64Val + ", 0");
    return res;
}

std::string CodeGen::genExpr(const Expression* expr) {
    if (!expr) {
        reportError(nullptr, "Null expression");
        return "0";
    }

    if (const auto* lit = dynamic_cast<const IntegerLiteralExpr*>(expr)) {
        return std::to_string(lit->getValue());
    }
    if (const auto* lit = dynamic_cast<const BoolLiteralExpr*>(expr)) {
        return lit->getValue() ? "1" : "0";
    }
    if (const auto* ident = dynamic_cast<const IdentifierExpr*>(expr)) {
        const VarInfo* var = lookupVar(ident->getName());
        if (!var) {
            reportError(ident, "Use of undeclared variable '" + ident->getName() + "'");
            return "0";
        }

        std::string reg = nextReg();
        emit(reg + " = load i64, ptr " + var->ptrReg + ", align 8");
        return reg;
    }
    if (const auto* un = dynamic_cast<const UnaryExpr*>(expr)) {
        return genUnary(un);
    }
    if (const auto* bin = dynamic_cast<const BinaryExpr*>(expr)) {
        return genBinary(bin);
    }
    if (const auto* call = dynamic_cast<const CallExpr*>(expr)) {
        return genCall(call);
    }

    reportError(expr, "Invalid or unsupported expression");
    return "0";
}

std::string CodeGen::genUnary(const UnaryExpr* expr) {
    std::string operand = genExpr(expr->getOperand());
    const std::string& op = expr->getOp();

    if (op == "-") {
        std::string res = nextReg();
        emit(res + " = sub i64 0, " + operand);
        return res;
    }
    if (op == "!") {
        std::string cmp = nextReg();
        std::string res = nextReg();
        emit(cmp + " = icmp eq i64 " + operand + ", 0");
        emit(res + " = zext i1 " + cmp + " to i64");
        return res;
    }

    reportError(expr, "Unknown unary operator '" + op + "'");
    return "0";
}

std::string CodeGen::genShortCircuit(const BinaryExpr* expr) {
    bool isAnd = (expr->getOp() == "&&");

    std::string lhsI1 = toBoolI1(genExpr(expr->getLhs()));
    std::string lhsEndBlock = currentLabel_;

    std::string rhsLabel = nextLabel(isAnd ? "and_rhs" : "or_rhs");
    std::string endLabel = nextLabel(isAnd ? "and_end" : "or_end");

    if (isAnd) {
        emit("br i1 " + lhsI1 + ", label %" + rhsLabel + ", label %" + endLabel);
    } else {
        emit("br i1 " + lhsI1 + ", label %" + endLabel + ", label %" + rhsLabel);
    }

    startBlock(rhsLabel);
    std::string rhsI1 = toBoolI1(genExpr(expr->getRhs()));
    std::string rhsEndBlock = currentLabel_;
    emitBrIfOpen(endLabel);

    startBlock(endLabel);
    std::string phiReg = nextReg();
    std::string shortVal = isAnd ? "false" : "true";
    emit(phiReg + " = phi i1 [ " + shortVal + ", %" + lhsEndBlock + " ], [ " + rhsI1 + ", %" + rhsEndBlock + " ]");

    std::string res = nextReg();
    emit(res + " = zext i1 " + phiReg + " to i64");
    return res;
}

std::string CodeGen::genBinary(const BinaryExpr* expr) {
    const std::string& op = expr->getOp();
    if (op == "&&" || op == "||") {
        return genShortCircuit(expr);
    }

    std::string lhs = genExpr(expr->getLhs());
    std::string rhs = genExpr(expr->getRhs());
    std::string res = nextReg();

    if (op == "+") { emit(res + " = add i64 "  + lhs + ", " + rhs); return res; }
    if (op == "-") { emit(res + " = sub i64 "  + lhs + ", " + rhs); return res; }
    if (op == "*") { emit(res + " = mul i64 "  + lhs + ", " + rhs); return res; }
    if (op == "/") { emit(res + " = sdiv i64 " + lhs + ", " + rhs); return res; }

    std::string_view pred;
    if (op == "==") pred = "eq";
    else if (op == "!=") pred = "ne";
    else if (op == "<")  pred = "slt";
    else if (op == "<=") pred = "sle";
    else if (op == ">")  pred = "sgt";
    else if (op == ">=") pred = "sge";
    else {
        reportError(expr, "Unknown binary operator '" + op + "'");
        return "0";
    }

    emit(res + " = icmp " + std::string(pred) + " i64 " + lhs + ", " + rhs);
    std::string ext = nextReg();
    emit(ext + " = zext i1 " + res + " to i64");
    
    return ext;
}

std::string CodeGen::genCall(const CallExpr* expr) {
    const auto* callee = dynamic_cast<const IdentifierExpr*>(expr->getCallee());
    if (!callee) {
        reportError(expr, "Callee must be a function identifier");
        return "0";
    }

    const std::string& name = callee->getName();
    auto fnIt = functions_.find(name);
    
    if (fnIt == functions_.end()) {
        reportError(expr, "Call to undeclared function '" + name + "'");
        return "0";
    }
    
    if (fnIt->second != expr->getArgs().size()) {
        reportError(expr, "Wrong number of arguments in call to '" + name + "'");
        return "0";
    }

    std::vector<std::string> argVals;
    argVals.reserve(expr->getArgs().size());
    for (const auto& arg : expr->getArgs()) { 
        argVals.push_back(genExpr(arg.get())); 
    }

    std::string res = nextReg();
    std::string callInst = res + " = call i64 @" + name + "(";
    for (size_t i = 0; i < argVals.size(); ++i) {
        if (i > 0) { callInst += ", "; }
        
        callInst += "i64 " + argVals[i];
    }
    callInst += ")";

    emit(callInst);
    return res;
}