# Modal
 
```mermaid
---
config:
  look: handDrawn
  handDrawnSeed: 7
  theme: base
  themeVariables:
    fontFamily: "Excalifont, Virgil, Segoe Print, Bradley Hand, Chalkboard SE, Comic Sans MS, cursive"
    fontSize: 16px
    lineColor: "#1e1e1e"
  flowchart:
    nodeSpacing: 28
    rankSpacing: 45
    subGraphTitleMargin:
      top: 12
      bottom: 18
---
flowchart TB
    subgraph TX["Transaction Interface"]
        direction LR
        T1("Transaction") ~~~ T2("Recovery manager") ~~~ T3("Buffer List")
    end
 
    subgraph BUF["Buffer Interface"]
        direction LR
        B1("Buffer manager") ~~~ B2("Buffer manager")
    end
 
    subgraph FILE["File Interface"]
        direction LR
        F1("File manager") ~~~ F2("Page") ~~~ F3("BlockId")
    end
 
    subgraph LOG["Log Interface"]
        direction LR
        L1("Log Manager") ~~~ L2("Log iterator")
    end
 
    DISK("Disk")
 
    TX ~~~ BUF
    BUF ~~~ FILE
    BUF ~~~ LOG
    FILE --> DISK
    LOG --> DISK
 
    classDef box fill:#ffffff,stroke:#1e1e1e,stroke-width:1.5px,color:#1e1e1e,fillStyle:solid
    class T1,T2,T3,B1,B2,F1,F2,F3,L1,L2,DISK box
    classDef layer fill:#ffffff,stroke:#1e1e1e,stroke-width:1.5px,color:#1e1e1e
    class TX,BUF,FILE,LOG layer
```
 