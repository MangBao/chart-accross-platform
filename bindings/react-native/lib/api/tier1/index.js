"use strict";
var __createBinding = (this && this.__createBinding) || (Object.create ? (function(o, m, k, k2) {
    if (k2 === undefined) k2 = k;
    var desc = Object.getOwnPropertyDescriptor(m, k);
    if (!desc || ("get" in desc ? !m.__esModule : desc.writable || desc.configurable)) {
      desc = { enumerable: true, get: function() { return m[k]; } };
    }
    Object.defineProperty(o, k2, desc);
}) : (function(o, m, k, k2) {
    if (k2 === undefined) k2 = k;
    o[k2] = m[k];
}));
var __exportStar = (this && this.__exportStar) || function(m, exports) {
    for (var p in m) if (p !== "default" && !Object.prototype.hasOwnProperty.call(exports, p)) __createBinding(exports, m, p);
};
Object.defineProperty(exports, "__esModule", { value: true });
exports.useQuickDMI = exports.useQuickBollinger = exports.useQuickKDJ = exports.useQuickRSI = exports.useQuickMACD = exports.useQuickEMA = exports.useQuickMA = void 0;
var useQuickMA_1 = require("./useQuickMA");
Object.defineProperty(exports, "useQuickMA", { enumerable: true, get: function () { return useQuickMA_1.useQuickMA; } });
var useQuickEMA_1 = require("./useQuickEMA");
Object.defineProperty(exports, "useQuickEMA", { enumerable: true, get: function () { return useQuickEMA_1.useQuickEMA; } });
var useQuickMACD_1 = require("./useQuickMACD");
Object.defineProperty(exports, "useQuickMACD", { enumerable: true, get: function () { return useQuickMACD_1.useQuickMACD; } });
var useQuickRSI_1 = require("./useQuickRSI");
Object.defineProperty(exports, "useQuickRSI", { enumerable: true, get: function () { return useQuickRSI_1.useQuickRSI; } });
var useQuickKDJ_1 = require("./useQuickKDJ");
Object.defineProperty(exports, "useQuickKDJ", { enumerable: true, get: function () { return useQuickKDJ_1.useQuickKDJ; } });
var useQuickBollinger_1 = require("./useQuickBollinger");
Object.defineProperty(exports, "useQuickBollinger", { enumerable: true, get: function () { return useQuickBollinger_1.useQuickBollinger; } });
var useQuickDMI_1 = require("./useQuickDMI");
Object.defineProperty(exports, "useQuickDMI", { enumerable: true, get: function () { return useQuickDMI_1.useQuickDMI; } });
__exportStar(require("./components"), exports);
//# sourceMappingURL=index.js.map