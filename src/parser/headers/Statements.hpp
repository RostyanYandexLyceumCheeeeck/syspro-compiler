#pragma once

#include <cstdint>

#include <Expressions.hpp>


class Statement : public AstNode {
public:
    using AstNode::AstNode;
};

using StmtPtr = std::unique_ptr<Statement>;


class ReturnStmt : public Statement {
    ExprPtr expr_;

public:
    ReturnStmt(ExprPtr expr, size_t line, size_t column): Statement(line, column), expr_(std::move(expr)) {}

    const Expression* getExpr() const { return expr_.get(); }

    nlohmann::ordered_json toJson() const override {
        nlohmann::ordered_json res;

        res["line"] = line_;
        res["column"] = column_;
        res["kind"] = "Return";
        res["elems"] = nlohmann::ordered_json::array();

        if (expr_) { res["elems"].push_back(expr_->toJson()); }
        return res;
    }
};


class DeclStmt : public Statement {
    bool isMutable_; // true = var, false = val
    IdentPtr name_;
    ExprPtr init_;

public:
    DeclStmt(bool isMutable, 
             IdentPtr name, 
             ExprPtr init, 
             size_t line, 
             size_t column): Statement(line, column),
                             isMutable_(isMutable),
                             name_(std::move(name)),
                             init_(std::move(init)) {}

    bool isMutable() const { return isMutable_; }
    const IdentifierExpr* getNameNode() const { return name_.get(); }
    const std::string& getName() const {
        static const std::string empty;
        return name_ ? name_->getName() : empty;
    }
    const Expression* getInit() const { return init_.get(); }

    nlohmann::ordered_json toJson() const override {
        nlohmann::ordered_json res;
        
        res["line"] = line_;
        res["column"] = column_;
        res["kind"] = "Declare";
        res["mut"] = isMutable_ ? "var" : "val";
        res["elems"] = nlohmann::ordered_json::array();

        if (name_) { res["elems"].push_back(name_->toJson()); }
        if (init_) { res["elems"].push_back(init_->toJson()); }
        return res;
    }
};


class AssignStmt : public Statement {
    IdentPtr name_;
    ExprPtr value_;

public:
    AssignStmt(IdentPtr name, 
               ExprPtr value, 
               size_t line, 
               size_t column): Statement(line, column),
                               name_(std::move(name)),
                               value_(std::move(value)) {}

    const IdentifierExpr* getNameNode() const { return name_.get(); }
    const std::string& getName() const {
        static const std::string empty;
        return name_ ? name_->getName() : empty;
    }
    const Expression* getValue() const { return value_.get(); }

    nlohmann::ordered_json toJson() const override {
        nlohmann::ordered_json res;
        
        res["line"] = line_;
        res["column"] = column_;
        res["kind"] = "Assign";
        res["elems"] = nlohmann::ordered_json::array();

        if (name_) { res["elems"].push_back(name_->toJson()); }
        if (value_) { res["elems"].push_back(value_->toJson()); }
        return res;
    }
};


class ExprStmt : public Statement {
    ExprPtr expr_;

public:
    ExprStmt(ExprPtr expr, size_t line, size_t column): Statement(line, column), expr_(std::move(expr)) {}

    const Expression* getExpr() const { return expr_.get(); }

    nlohmann::ordered_json toJson() const override {
        if (expr_) { return expr_->toJson(); }
        return nlohmann::ordered_json::object();
    }
};


class BlockStmt : public Statement {
    std::vector<StmtPtr> statements_;

public:
    BlockStmt(std::vector<StmtPtr> statements, 
              size_t line, 
              size_t column): Statement(line, column), 
                              statements_(std::move(statements)) {}

    const std::vector<StmtPtr>& getStatements() const { return statements_; }

    nlohmann::ordered_json toJson() const override {
        nlohmann::ordered_json res;
  
        res["line"] = line_;
        res["column"] = column_;
        res["kind"] = "Block";
        res["elems"] = nlohmann::ordered_json::array();

        for (const auto& stmt : statements_) {
            if (stmt) { res["elems"].push_back(stmt->toJson()); }
        }
        return res;
    }
};


class IfStmt : public Statement {
    ExprPtr condition_;
    StmtPtr thenBranch_;
    StmtPtr elseBranch_; // nullptr <==> don't else

public:
    IfStmt(ExprPtr condition, 
           StmtPtr thenBranch, 
           StmtPtr elseBranch, 
           size_t line, 
           size_t column): Statement(line, column),
                           condition_(std::move(condition)),
                           thenBranch_(std::move(thenBranch)),
                           elseBranch_(std::move(elseBranch)) {}

    const Expression* getCondition() const { return condition_.get(); }
    const Statement* getThenBranch() const { return thenBranch_.get(); }
    const Statement* getElseBranch() const { return elseBranch_.get(); }

    nlohmann::ordered_json toJson() const override {
        nlohmann::ordered_json res;
        
        res["line"] = line_;
        res["column"] = column_;
        res["kind"] = "If";
        res["elems"] = nlohmann::ordered_json::array();

        if (condition_) { res["elems"].push_back(condition_->toJson()); }
        if (thenBranch_) { res["elems"].push_back(thenBranch_->toJson()); }
        if (elseBranch_) { res["elems"].push_back(elseBranch_->toJson()); }
        return res;
    }
};


class WhileStmt : public Statement {
    ExprPtr condition_;
    StmtPtr body_;

public:
    WhileStmt(ExprPtr condition, 
              StmtPtr body, 
              size_t line, 
              size_t column): Statement(line, column),
                              condition_(std::move(condition)),
                              body_(std::move(body)) {}

    const Statement* getBody() const { return body_.get(); }
    const Expression* getCondition() const { return condition_.get(); }

    nlohmann::ordered_json toJson() const override {
        nlohmann::ordered_json res;

        res["line"] = line_;
        res["column"] = column_;
        res["kind"] = "While";
        res["elems"] = nlohmann::ordered_json::array();

        if (condition_) { res["elems"].push_back(condition_->toJson()); }
        if (body_) { res["elems"].push_back(body_->toJson()); }
        return res;
    }
};


class BreakStmt : public Statement {
public:
    using Statement::Statement;

    nlohmann::ordered_json toJson() const override {
        nlohmann::ordered_json res;
        
        res["line"] = line_;
        res["column"] = column_;
        res["kind"] = "Break";
        res["elems"] = nlohmann::ordered_json::array();
        
        return res;
    }
};


class ContinueStmt : public Statement {
public:
    using Statement::Statement;

    nlohmann::ordered_json toJson() const override {
        nlohmann::ordered_json res;
        
        res["line"] = line_;
        res["column"] = column_;
        res["kind"] = "Continue";
        res["elems"] = nlohmann::ordered_json::array();
        
        return res;
    }
};


class ErrorStmt : public Statement {
public:
    using Statement::Statement;

    nlohmann::ordered_json toJson() const override {
        nlohmann::ordered_json res;
        
        res["line"] = line_;
        res["column"] = column_;
        res["kind"] = "Error";
        res["elems"] = nlohmann::ordered_json::array();
        
        return res;
    }
};