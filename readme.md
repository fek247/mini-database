# Modal Architecture
 
```mermaid
---
config:
  look: handDrawn
  htmlLabels: false
  handDrawnSeed: 7
  theme: base
  themeVariables:
    fontFamily: "Helvetica, Arial, sans-serif"
    fontSize: 16px
    lineColor: "#1e1e1e"
    textColor: "#1e1e1e"
    titleColor: "#1e1e1e"
    primaryColor: "#ffffff"
    primaryTextColor: "#1e1e1e"
    primaryBorderColor: "#1e1e1e"
    clusterBkg: "#ffffff"
    clusterBorder: "#1e1e1e"
  flowchart:
    htmlLabels: false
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
```
 