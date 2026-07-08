void Parser()
{
    Function();
}

void Function()
{
    Type();
    if(getToken() == "id")
    {
        Advance();
        if(getToken() == '(')
        {
            Advance();
            ArgList();
            if(getToken()==')')
            {
                Advance();
                CompoundStmt();
            }
            else
            {
                cout << "Error" << endl;
                return;
            }
        }
        else
        {
            cout << "Error" << endl;
            return;
        }
    }
    else
    {
        cout << "Error" << endl;
        return;
    }
}

void ArgList()
{
    Arg();
    BPrime();
}

void BPrime()
{
    if(getToken()==',')
    {
        Advance();
        Arg();
        BPrime();
    }
}

void Arg()
{
    Type();
    if(getToken()=="id")
    {
        Advance();
    }
    else
    {
        cout << "Error" << endl;
        return;
    }
}

void Declaration()
{
    Type();
    IdentList();
    if(getToken()=="::")
    {
        Advance();
    }
    else
    {
        cout << "Error" << endl;
        return;
    }
}

void Type()
{
    if(getToken()=="Adadi")
    {
        Advance();
    }
    else if(getToken()=="Ashriya")
    {
        Advance();
    }
    else if(getToken()=="Harf")
    {
        Advance();
    }
    else if(getToken()=="Matn")
    {
        Advance();
    }
    else if(getToken()=="Mantiqi")
    {
        Advance();
    }
    else 
    {
        cout << "Error" << endl;
        return;
    }
}

void IdentList()
{
    if(getToken()=="id")
    {
        Advance();
        W();
    }
    else
    {
        cout << "Error" << endl;
        return;
    }
}

void W()
{
    if(getToken()==',')
    {
        Advance();
        IdentList();
    }
}

void open_stmt()
{
    if(getToken()=="Agar")
    {
        Advance();
        if(getToken()==')')
        {
            Advance();
            Expr();
            if(getToken()==')')
            {
                Advance();
                Z();
            }
            else
            {
                cout << "Error" << endl;
                return;
            }
        }
        else
        {
            cout << "Error" << endl;
            return;
        }
    }
    else
    {
        cout << "Error" << endl;
        return;
    }
}

void ForStmt()
{
    if(getToken()=="for")
    {
        Advance();
        if(getToken()=='(')
        {
            Advance();
            Expr();
            if(getToken()=="::")
            {
                Advance();
                OptExpr();
                if(getToken()=="::")
                {
                    Advance();
                    OptExpr();
                    if(getToken()==')')
                    {
                        Advance();
                        Stmt();
                    }
                    else
                    {
                        cout << "Error" << endl;
                        return;
                    }
                }
                else
                {
                    cout << "Error" << endl;
                    return;
                }
            }
            else 
            {
                cout << "Error" << endl;
                return;
            }
        }
        else
        {
            cout << "Error" << endl;
            return;
        }
    }
    else
    {
        cout << "Error" << endl;
        return;
    }
}

void WhileStmt()
{
    if(getToken()=="while")
    {
        Advance();
        if(getToken()=='(')
        {
            Advance();
            Expr();
            if(getToken()==')')
            {
                Advance();
                Stmt();
            }
            else
            {
                cout << "Error" << endl;
                return;
            }
        }
        else
        {
            cout << "Error" << endl;
            return;
        }
    }
    else
    {
        cout << "Error" << endl;
        return;
    }
}

void CompoundStmt()
{
    if(getToken()=='{')
    {
        Advance();
        StmtList();
        if(getToken()=='}')
        {
            Advance();
        }
        else
        {
            cout << "Error" << endl;
            return;
        }
    }
    else
    {
        cout << "Error" << endl;
        return;
    }
}

void StmtList()
{
    NPrime();
}

void Rvalue()
{
    Mag();
    PPrime();
}

void Compare()
{
    if(getToken=="==")
    {
        Advance();
    }
    else if(getToken()=='<')
    {
        Advance();
    }
    else if(getToken()=='>')
    {
        Advance();
    }
    else if(getToken()=="<=")
    {
        Advance();
    }
    else if(getToken()==">=")
    {
        Advance();
    }
    else if(getToken()=="!=")
    {
        Advance();
    }
    else if(getToken()=="<>")
    {
        Advance();
    }
    else
    {
        cout << "Error" << endl;
        return;
    }
}

void Mag()
{
    Term();
    RPrime();
}

void RPrime()
{
    if(getToken()=='+')
    {
        Term();
        RPrime();
    }
    else if(getToken()=='-')
    {
        Term();
        RPrime();
    }
}

void Term()
{
    Factor();
    SPrime();
}

void SPrime()
{
    if(getToken()=='*')
    {
        Advance();
        Factor();
        SPrime();
    }
    else if(getToken()=='/')
    {
        Advance();
        Factor();
        SPrime();
    }
}

void Factor()
{
    if(getToken()=='(')
    {
        Advance();
        Expr();
        if(getToken()==')')
        {
            Advance();
        }
        else
        {
            cout << "Error" << endl;
            return;
        }
    }
    else if(getToken()=="id")
    {
        Advance();
    }
    else if(getToken=='number')
    {
        Advance();
    }
    else
    {
        cout << "Error" << endl;
        return;
    }
}